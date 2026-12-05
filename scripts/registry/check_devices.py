"""Prüft die Gerätedateien der Device-Registry (devices/*.json).

Fehler (Exit-Code 1):
  1. Datei ist kein gültiges JSON oder verletzt devices/schema.json; Dateiname ist nicht gleich id.
  2. Kein Makro in den Headern ergibt diese DEVICE_ID.
  3. name ist nicht gleich dem DEVICE_NAME dieser Makros (bei mehreren Makros mit derselben ID müssen alle passen).
  4. nr ist nicht gleich dem DEVICE_NR dieser Makros (oder ein Makro setzt kein DEVICE_NR).
  5. Eine Nummer ist nicht eindeutig: Ein DEVICE_NR-Wert gehört zu mehreren DEVICE_IDs (verglichen wird auch mit
     den DEVICE_HW_ID-Werten anderer Geräte), oder eine DEVICE_ID hat verschiedene DEVICE_NR.
  6. Das GitHub-Konto maintainer gibt es nicht, oder die Schreibweise weicht vom Konto ab. Abfrage über die
     GitHub-API (mit GITHUB_TOKEN, falls gesetzt); ist sie nicht erreichbar, ist das in der CI ein Fehler, lokal nur
     ein Hinweis. --offline überspringt die Prüfung.

Warnung (kein Fehler):
  7. Ein Makro ergibt denselben DEVICE_NAME wie ein Gerät der Registry, aber eine andere DEVICE_ID. Das deutet auf
     einen zweiten Header-Block für dieselbe Hardware; Firmware mit diesem Makro meldet eine ID, die die Registry
     nicht kennt.

Makros ohne Gerätedatei sind kein Fehler. Die README-Regeln der Header (Makro aus ID abgeleitet, Längen)
prüft dieses Skript nicht. Bilder und devices.json liegen im Repo OpenKNX/OpenKNX.github.io und werden dort geprüft.

DEVICE_ID, DEVICE_NAME und DEVICE_NR werden wie im Firmware-Build ermittelt: Jedes Makro, das in einer #if/#ifdef/#elif-Zeile
vorkommt, wird einzeln mit -D<Makro> durch den C-Präprozessor geschickt (HardwareConfig.h).

Aufruf: python scripts/registry/check_devices.py [--repo .] [--cpp cpp] [--offline]
Braucht das Python-Paket jsonschema und den C-Präprozessor cpp (gcc).
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
import urllib.error
import urllib.parse
import urllib.request

from jsonschema import Draft202012Validator

COND = re.compile(r"^\s*#\s*(?:if|ifdef|elif|ifndef)\b(.*)$")
MACRO = re.compile(r"\b[A-Z][A-Z0-9_]{2,}\b")
NOT_DEVICE = {"DEVICE_ID", "DEVICE_NAME", "DEVICE_NR", "DEVICE_HW_ID", "PREFIX_ID", "PREFIX_NAME"}
LITERAL = re.compile(r'"((?:[^"\\]|\\.)*)"')
NUMBER = re.compile(r"^\(*\s*(0[xX][0-9A-Fa-f]+|[1-9][0-9]*|0)[uUlL]*\s*\)*$")

errors = []
warnings = []


def error(path, msg):
    errors.append((path, msg))
    if os.environ.get("GITHUB_ACTIONS"):
        print(f"::error file={path}::{msg}")
    else:
        print(f"FEHLER {path}: {msg}")


def warning(path, msg):
    warnings.append((path, msg))
    if os.environ.get("GITHUB_ACTIONS"):
        print(f"::warning file={path}::{msg}")
    else:
        print(f"WARNUNG {path}: {msg}")


def literal(text):
    """String-Literal(e) aus der Präprozessor-Ausgabe, None wenn es kein reines Literal ist."""
    parts = LITERAL.findall(text or "")
    if not parts or LITERAL.sub("", text).strip():
        return None
    return "".join(parts)


def number(text, macro):
    """Zahlwert aus der Präprozessor-Ausgabe; None = nicht definiert, False = keine Zahl."""
    text = (text or "").strip()
    if text == macro:
        return None
    m = NUMBER.match(text)
    return int(m.group(1), 0) if m else False


def github_login(name):
    """Login des GitHub-Kontos in der Schreibweise des Kontos, None wenn es das Konto nicht gibt.
    Wirft OSError, wenn die API nicht erreichbar ist oder anders als 200/404 antwortet."""
    req = urllib.request.Request(f"https://api.github.com/users/{urllib.parse.quote(name)}",
                                 headers={"Accept": "application/vnd.github+json", "User-Agent": "OpenKNX-registry"})
    token = os.environ.get("GITHUB_TOKEN")
    if token:
        req.add_header("Authorization", f"Bearer {token}")
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            return json.load(r)["login"]
    except urllib.error.HTTPError as e:
        if e.code == 404:
            return None
        raise OSError(f"GitHub-API antwortet {e.code}") from e


def is_number(value):
    return isinstance(value, int) and not isinstance(value, bool)


def header_devices(repo, cpp):
    """Liste (Makro, DEVICE_ID, DEVICE_NAME, DEVICE_NR, DEVICE_HW_ID) für alle Makros aus den Headern."""
    inc = os.path.join(repo, "include")
    candidates = set()
    for root, _, files in os.walk(inc):
        for f in files:
            if not f.endswith(".h"):
                continue
            with open(os.path.join(root, f), encoding="utf-8") as fh:
                for line in fh:
                    m = COND.match(line)
                    if m:
                        candidates.update(x for x in MACRO.findall(m.group(1)) if x not in NOT_DEVICE)

    result = []
    fd, probe = tempfile.mkstemp(suffix=".c")
    try:
        with os.fdopen(fd, "w", encoding="utf-8") as fh:
            fh.write('#include "HardwareConfig.h"\n@@ID@@ DEVICE_ID\n@@NAME@@ DEVICE_NAME\n'
                     '@@NR@@ DEVICE_NR\n@@HWID@@ DEVICE_HW_ID\n')
        for macro in sorted(candidates):
            r = subprocess.run([cpp, "-P", "-I", inc, f"-D{macro}", probe],
                               capture_output=True, text=True, encoding="utf-8")
            if r.returncode != 0:
                continue  # Hilfs- und Optionsmakros, die allein nicht übersetzbar sind
            dev_id = name = nr = hwid = None
            for line in r.stdout.splitlines():
                if line.startswith("@@ID@@"):
                    dev_id = literal(line[6:].strip())
                elif line.startswith("@@NAME@@"):
                    name = literal(line[8:].strip())
                elif line.startswith("@@NR@@"):
                    nr = number(line[6:], "DEVICE_NR")
                elif line.startswith("@@HWID@@"):
                    hwid = number(line[8:], "DEVICE_HW_ID")
            if dev_id is not None:
                result.append((macro, dev_id, name, nr, hwid))
    finally:
        os.unlink(probe)
    return result


def group(entries, index):
    """Makros nach dem Wert an Position index gruppieren, sortiert."""
    result = {}
    for entry in entries:
        result.setdefault(entry[index], []).append(entry[0])
    return sorted(result.items(), key=lambda x: str(x[0]))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=".")
    ap.add_argument("--cpp", default="cpp")
    ap.add_argument("--offline", action="store_true", help="GitHub-Konten (maintainer) nicht prüfen")
    args = ap.parse_args()

    devdir = os.path.join(args.repo, "devices")
    with open(os.path.join(devdir, "schema.json"), encoding="utf-8") as fh:
        validator = Draft202012Validator(json.load(fh))

    files = sorted(f for f in os.listdir(devdir) if f.endswith(".json") and f != "schema.json")
    devices = {}
    for f in files:
        path = f"devices/{f}"
        try:
            with open(os.path.join(devdir, f), encoding="utf-8-sig") as fh:
                data = json.load(fh)
        except (OSError, ValueError) as e:
            error(path, f"kein gültiges JSON: {e}")
            continue
        valid = True
        for e in sorted(validator.iter_errors(data), key=lambda e: list(e.absolute_path)):
            where = "/".join(str(p) for p in e.absolute_path) or "(Wurzel)"
            error(path, f"Schema: {where}: {e.message}")
            valid = False
        if isinstance(data, dict) and data.get("id") != f[:-5]:
            error(path, f"Dateiname passt nicht zu id \"{data.get('id')}\"")
            valid = False
        if valid:
            devices[data["id"]] = (path, data)

    headers = header_devices(args.repo, args.cpp)
    by_id = {}
    for macro, dev_id, name, nr, hwid in headers:
        by_id.setdefault(dev_id, []).append((macro, name, nr))

    for dev_id, (path, data) in devices.items():
        entries = by_id.get(dev_id)
        if not entries:
            error(path, f"kein Makro in den Headern ergibt DEVICE_ID \"{dev_id}\"")
            continue
        for name, macros in group(entries, 1):
            if name != data["name"]:
                error(path, f"name \"{data['name']}\" passt nicht zu DEVICE_NAME \"{name}\" ({', '.join(macros)})")
        want = int(data["nr"], 16) if "nr" in data else None
        for nr, macros in group(entries, 2):
            if nr is False:
                error(path, f"DEVICE_NR ist keine Zahl ({', '.join(macros)})")
            elif nr != want:
                have = "fehlt" if nr is None else f"0x{nr:04X}"
                error(path, f"nr {data.get('nr', 'fehlt')} passt nicht zu DEVICE_NR {have} ({', '.join(macros)})")

    # 5. Eindeutigkeit über alle Header, auch gegen die DEVICE_HW_ID anderer Geräte
    owners = {}
    for macro, dev_id, name, nr, hwid in headers:
        for value in (nr, hwid):
            if is_number(value):
                owners.setdefault(value, set()).add(dev_id)
    for dev_id, entries in sorted(by_id.items()):
        path = devices[dev_id][0] if dev_id in devices else "include/HardwareConfig"
        nrs = sorted({nr for _, _, nr in entries if is_number(nr)})
        if len(nrs) > 1:
            error(path, f"DEVICE_ID \"{dev_id}\" hat verschiedene DEVICE_NR: " + ", ".join(f"0x{n:04X}" for n in nrs))
        for nr in nrs:
            others = sorted(owners[nr] - {dev_id})
            if others:
                error(path, f"DEVICE_NR 0x{nr:04X} von \"{dev_id}\" ist auch vergeben an: {', '.join(others)}")

    # 6. maintainer: GitHub-Konto vorhanden, Schreibweise wie im Konto
    if not args.offline:
        logins = {}
        for dev_id, (path, data) in sorted(devices.items()):
            name = data["maintainer"]
            if name not in logins:
                try:
                    logins[name] = github_login(name)
                except OSError as e:
                    logins[name] = e
            login = logins[name]
            if isinstance(login, OSError):
                if os.environ.get("GITHUB_ACTIONS"):
                    error(path, f"maintainer \"{name}\" nicht prüfbar: {login}")
                else:
                    print(f"Hinweis {path}: maintainer \"{name}\" nicht prüfbar ({login})")
            elif login is None:
                error(path, f"maintainer \"{name}\": dieses GitHub-Konto gibt es nicht")
            elif login != name:
                error(path, f"maintainer \"{name}\": das GitHub-Konto schreibt sich \"{login}\"")

    # 7. Warnung: gleicher DEVICE_NAME wie ein Gerät der Registry, aber andere DEVICE_ID
    by_name = {data["name"]: (dev_id, path) for dev_id, (path, data) in devices.items()}
    for dev_id, entries in sorted(by_id.items()):
        for name, macros in group(entries, 1):
            if name in by_name and by_name[name][0] != dev_id:
                warning(by_name[name][1], f"{', '.join(macros)} ergibt DEVICE_NAME \"{name}\" wie dieses Gerät, "
                        f"aber DEVICE_ID \"{dev_id}\"")

    print(f"{len(files)} Gerätedateien geprüft, {len(errors)} Fehler, {len(warnings)} Warnung{'' if len(warnings) == 1 else 'en'}")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
