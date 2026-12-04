# Chatterino Custom v5 – gemeinsamer v4+v5-Windows-Build

**Entwicklungsstand:** `dev/v5-hardening`, baut auf `dev/v4-rendering` und allen v3-/v2-Patches auf. Keine Änderungen an der funktionierenden v2-Version auf `main`.

## V5-Hardening

1. **Portable-Zugangsdaten zuverlässig löschen:** `Credentials::erase` bearbeitete vorher eine temporäre Kopie von `QJsonDocument::object()`. Damit konnte das Löschen in der unverschlüsselten portablen Datei `credentials.json` wirkungslos bleiben. Eine neue Hilfsfunktion entfernt Einträge aus einem echten `QJsonObject`, schreibt das geänderte Objekt in das Dokument zurück und speichert nur bei vorhandenen Einträgen.
2. **Bilddekodierung begrenzen:** Bilder mit ungültigen Abmessungen, zu großer Pixelmenge oder mehr als **4096 Frames** werden vor der Dekodierung abgelehnt. Die Pixel-/Framebudget-Prüfung arbeitet ganzzahlig ohne Überlauf. Bei beschädigten Bildern wird die Frame-Dekodierung abgebrochen, statt alle restlichen Frames wiederholt zu versuchen. Bild-Debuglogs geben die potenziell vertrauliche URL nicht mehr aus.
3. **Vier neue Regressionstests:** `PortableCredentials.*` und `ImageDecodeLimits.*` testen Löschung samt JSON-Roundtrip, fehlende Schlüssel, gewöhnliche Bilder und extreme Bildmetadaten.

**Einschränkung:** Portable Chatterino speichert Zugangsdaten weiterhin in `credentials.json` ohne Verschlüsselung, weil der portable Modus die Betriebssystem-Keychain absichtlich nicht nutzt. ZIP und Portable-Ordner nicht weitergeben, wenn dort reale Kontodaten liegen.

## Ein gemeinsamer Build für v4 + v5

Der Windows-Workflow im Zweig `dev/v5-hardening` wendet **alle sieben Patches** nacheinander an:
Original Chatterino 2.5.6 → v2-Audit → v3-Cache-Key → v3-Network-Hardening → v3-Channel-Locks → v3-Ratelimit-Locks → **v4-Rendering** → **v5-Hardening**.

Danach wird die Windows-EXE **einmal** unter MSVC/Qt gebaut, mit `BUILD_TESTS=ON`, und führt die gezielten v3-v5-GTests aus. Ein erfolgreiches Artefakt heißt `Chatterino-2.5.6-Custom-v5-Windows-x64` und enthält die Datei `modes` mit `portable`. Der `v5`-Name bezeichnet die gemeinsame Version **einschließlich v4**; es sind keine zwei EXE-Dateien.

### GitHub Actions im Browser

1. [Windows-Workflow](https://github.com/d9x6b/chatterino-custom/actions/workflows/build-chatterino-windows.yml) öffnen.
2. `Run workflow` auswählen und die Branch **`dev/v5-hardening`** einstellen.
3. Starten. Anschließend unter **Artifacts** das ZIP aus dem **erfolgreichen** Lauf herunterladen.

### Ein einziger Befehl über die GitHub CLI

Wenn die GitHub CLI `gh` installiert und angemeldet ist:

```powershell
gh workflow run build-chatterino-windows.yml --repo d9x6b/chatterino-custom --ref dev/v5-hardening
```

Der Befehl stößt den Cloud-Build an; er kompiliert **nicht lokal** auf dem Windows-PC. Unter GitHub Actions lässt sich später das fertiggebaute ZIP herunterladen.

## Prüfstatus

- [Schnellprüfung aller sieben Patches #47250957797](https://github.com/d9x6b/chatterino-custom/actions/runs/47250957797): **bestanden**, SHA-256, Git-Patchfolge, Diff-Whitespace und Test-Dateien.
- [Zusammengefasster Windows-v5-Build #47251028468](https://github.com/d9x6b/chatterino-custom/actions/runs/47251028468): wurde gestartet; ein endgültiger Erfolg ist noch **nicht** bestätigt.
- Die Windows-Kompilierung, die Ausführung der neuen Qt-Tests und der visuelle Rendering-Praxistest sind für diesen Entwicklungsstand noch nicht als bestanden bestätigt.

## Praxistest

Prüfe Start und Portable-Modus, persistente Einstellungen, Login/Logout und Kontotrennung, Twitch/BTTV/FFZ/7TV-Emotes, animierte und geschichtete Emotes, lange Chatverläufe, schnelles Scrollen und Verstecken/Einblenden von Tabs. Für Tests bitte **eine eigene Kopie des Portable-Ordners** verwenden und keine OAuth-Tokens oder `credentials.json` hochladen.
