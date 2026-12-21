"""Prüft die Applikationsliste (applications/*.json).

Fehler (Exit-Code 1):
  1. Datei ist kein gültiges JSON oder verletzt applications/schema.json.
  2. Dateiname ist nicht gleich name + .json.
  3. Das Repo gibt es nicht, es ist nicht öffentlich oder heißt anders (umbenannt).
  4. Das GitHub-Konto maintainer gibt es nicht, oder die Schreibweise weicht vom Konto ab.
  5. Zwei name unterscheiden sich nur in Groß-/Kleinschreibung (gleiche name schließt schon 2 aus).
  6. Eine AppId steht in mehr als einer Applikation mit vollem Eintrag, außer zwischen einer Applikation und der in
     ihrem supersededBy genannten.
  7. supersededBy nennt keine Applikation mit vollem Eintrag, oder diese hat keine AppId der Applikation.
  3 und 4 fragen die GitHub-API ab (mit GITHUB_TOKEN, falls gesetzt); ist sie nicht erreichbar, ist das in der CI ein
  Fehler, lokal nur ein Hinweis. --offline überspringt beide.

Warnung (kein Fehler):
  8. Eine AppId hat die OpenKnxId 0xAF (interne Entwickler-ID).
  9. Eine AppId eines Eintrags im Basismodus (catalog: basic) steht auch in einem anderen Eintrag.

Aufruf: python scripts/registry/check_applications.py [--repo .] [--offline]
Braucht das Python-Paket jsonschema.
"""
import argparse
import json
import os
import sys
import urllib.error
import urllib.request

from jsonschema import Draft202012Validator
from referencing import Registry, Resource

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_devices import github_login  # noqa: E402

errors = []
warnings = []


def error(path, msg):
    errors.append((path, msg))
    print(f"::error file={path}::{msg}" if os.environ.get("GITHUB_ACTIONS") else f"FEHLER {path}: {msg}")


def warning(path, msg):
    warnings.append((path, msg))
    print(f"::warning file={path}::{msg}" if os.environ.get("GITHUB_ACTIONS") else f"WARNUNG {path}: {msg}")


def offline_problem(path, what, e):
    if os.environ.get("GITHUB_ACTIONS"):
        error(path, f"{what} nicht prüfbar: {e}")
    else:
        print(f"Hinweis {path}: {what} nicht prüfbar ({e})")


def github_repo(owner_repo):
    """full_name und private des Repos (nach einer Umbenennung der neue Name), None wenn es das Repo nicht gibt.
    Wirft OSError, wenn die API nicht erreichbar ist oder anders als 200/404 antwortet."""
    req = urllib.request.Request(f"https://api.github.com/repos/{owner_repo}",
                                 headers={"Accept": "application/vnd.github+json", "User-Agent": "OpenKNX-registry"})
    token = os.environ.get("GITHUB_TOKEN")
    if token:
        req.add_header("Authorization", f"Bearer {token}")
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            data = json.load(r)
            return data["full_name"], data["private"]
    except urllib.error.HTTPError as e:
        if e.code == 404:
            return None
        raise OSError(f"GitHub-API antwortet {e.code}") from e


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=".")
    ap.add_argument("--offline", action="store_true", help="Repos und GitHub-Konten nicht prüfen")
    args = ap.parse_args()

    appdir = os.path.join(args.repo, "applications")
    schemas = []
    for p in ("applications/schema.json", "devices/schema.json"):
        with open(os.path.join(args.repo, p), encoding="utf-8") as fh:
            schemas.append(json.load(fh))
    registry = Registry().with_resources([(s["$id"], Resource.from_contents(s)) for s in schemas])
    validator = Draft202012Validator(schemas[0], registry=registry)

    files = sorted(f for f in os.listdir(appdir) if f.endswith(".json") and f != "schema.json")
    apps = []  # (path, Applikation, repo)
    invalid = set()  # name der Applikationen in ungültigen Dateien, gegen Folgefehler bei supersededBy
    for f in files:
        path = f"applications/{f}"
        try:
            with open(os.path.join(appdir, f), encoding="utf-8-sig") as fh:
                data = json.load(fh)
        except (OSError, ValueError) as e:
            error(path, f"kein gültiges JSON: {e}")
            continue
        problems = sorted(validator.iter_errors(data), key=lambda e: [str(p) for p in e.absolute_path])
        for e in problems:
            where = "/".join(str(p) for p in e.absolute_path) or "(Wurzel)"
            error(path, f"Schema: {where}: {e.message}")
        if problems:
            if isinstance(data, dict):
                invalid.add(data.get("name"))
            continue
        if f != data["name"] + ".json":
            error(path, f"Dateiname passt nicht zu name \"{data['name']}\" (erwartet {data['name']}.json)")
        apps.append((path, data, data["repo"]))

    # 3. und 4. über die GitHub-API
    if not args.offline:
        for path, repo in sorted({(p, r) for p, _, r in apps}):
            owner_repo = repo.removeprefix("https://github.com/")
            try:
                found = github_repo(owner_repo)
            except OSError as e:
                offline_problem(path, f"repo \"{repo}\"", e)
                continue
            if found is None:
                error(path, f"repo \"{repo}\": dieses Repo gibt es nicht")
            elif found[1]:
                error(path, f"repo \"{repo}\" ist nicht öffentlich")
            elif found[0] != owner_repo:
                error(path, f"repo \"{repo}\" heißt auf GitHub \"{found[0]}\"")
        logins = {}
        for path, app, _ in apps:
            name = app["maintainer"]
            if name not in logins:
                try:
                    logins[name] = github_login(name)
                except OSError as e:
                    logins[name] = e
            login = logins[name]
            if isinstance(login, OSError):
                offline_problem(path, f"maintainer \"{name}\"", login)
            elif login is None:
                error(path, f"maintainer \"{name}\": dieses GitHub-Konto gibt es nicht")
            elif login != name:
                error(path, f"maintainer \"{name}\": das GitHub-Konto schreibt sich \"{login}\"")

    # 5. name eindeutig ohne Groß-/Kleinschreibung
    by_name = {}
    for path, app, _ in apps:
        key = app["name"].lower()
        if key in by_name:
            error(path, f"name \"{app['name']}\" unterscheidet sich von {by_name[key]} nur in Groß-/Kleinschreibung")
        else:
            by_name[key] = path

    full = [(path, app) for path, app, _ in apps if app.get("catalog") != "basic"]
    full_by_name = {app["name"]: app for _, app in full}

    # 7. supersededBy: Nachfolger mit vollem Eintrag, der eine AppId übernimmt
    for path, app in full:
        target = app.get("supersededBy")
        if target is None or target in invalid:
            continue
        if target not in full_by_name:
            error(path, f"supersededBy \"{target}\": keine Applikation mit vollem Eintrag")
        elif not set(app["variants"]) & set(full_by_name[target]["variants"]):
            error(path, f"supersededBy \"{target}\": {target} übernimmt keine AppId von {app['name']}")

    # 6. AppId eindeutig, 8. interne IDs, 9. Basismodus
    owners = {}
    for path, app, _ in apps:
        for appid in app["variants"]:
            owners.setdefault(appid, []).append((path, app))
            if appid.startswith("0xAF"):
                warning(path, f"{app['name']}: AppId {appid} ist eine interne Entwickler-ID (OpenKnxId 0xAF)")
    for appid, entries in sorted(owners.items()):
        for i, (path, app) in enumerate(entries):
            for other_path, other in entries[:i]:
                if "catalog" in app or "catalog" in other:
                    warning(path, f"{app['name']}: AppId {appid} steht auch bei {other['name']} ({other_path}), "
                                  "Eintrag im Basismodus")
                elif app.get("supersededBy") != other["name"] and other.get("supersededBy") != app["name"]:
                    error(path, f"{app['name']}: AppId {appid} steht auch bei {other['name']} ({other_path})")

    print(f"{len(files)} Applikationsdateien geprüft, {len(errors)} Fehler, "
          f"{len(warnings)} Warnung{'' if len(warnings) == 1 else 'en'}")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
