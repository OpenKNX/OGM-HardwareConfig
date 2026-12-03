# Testdateien der Gerätedateien

Konzept und Autor: Erkan Çolak

`valid/`: Referenzdateien, die zusammen jedes Feld und jeden Bauteiltyp nutzen, mit dem Header, den der Generator daraus schreibt (`*.generated.h`).

`invalid/`: je Datei genau ein Fehler (Name = Fehler). Schema-Prüfung (ajv) und Editor-Prüfung müssen jede ablehnen; die CI
vergleicht beide auf diesen Dateien und auf allen gültigen Dateien (`devices/`, `families/`, `valid/`).
Eine neue Regel im Schema bekommt hier eine Datei dazu.
