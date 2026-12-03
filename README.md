# Chatterino 2.5.6 – Custom Windows Build

Inoffizieller Windows-x64-Build von Chatterino v2.5.6 mit gezielten Korrekturen für Stabilität und Ressourcenverwaltung.

## Entwicklungsstand

- **v1:** Bisheriger Patch `chatterino2-2.5.6-audit.patch` (Rückfalloption).
- **v2:** Aktiver Patch `chatterino2-2.5.6-audit-v2.patch`. Enthält alle v1-Korrekturen plus Verbesserungen an Bild-/HTTP-Cache, Timeouts und Backoff.
- Das Build-Skript lädt die passende Chatterino-Version samt Git-Submodulen, überprüft die Patch-Prüfsumme, baut Windows x64 und erstellt ein ZIP mit `chatterino.exe` und benötigten DLLs.
- Portable-Modus: Die Datei `modes` mit Inhalt `portable` wird beim Paketieren neben `chatterino.exe` angelegt, damit Testeinstellungen lokal bleiben.
- Ein dedizierter MSVC-Test unter `ci-tests/backoff.cpp` sichert die Wiederverbindungsintervalle gegen Overflow ab.

## Download

Öffne **[GitHub Actions](https://github.com/d9x6b/chatterino-custom/actions/workflows/build-chatterino-windows.yml)**, wähle einen **erfolgreichen** Lauf und lade unten unter **Artifacts** das Paket `Chatterino-2.5.6-Custom-Windows-x64` herunter. Bei fehlgeschlagenen oder noch laufenden Durchläufen gibt es keine fertige EXE.

## Wichtige Einschränkungen

Ein grüner Build garantiert nicht, dass die App unter allen Windows-Konfigurationen fehlerfrei läuft. Die Anwendung ist nicht digital signiert. Es gibt bisher **keinen belastbaren Benchmark-Nachweis** für eine RAM-/CPU-Verbesserung gegenüber der Originalfassung.

Bitte keine Twitch-OAuth-Tokens, Benutzerdateien oder unbereinigten Logs in öffentliche Issues hochladen.

Siehe [Smoke-Test-Checkliste](SMOKE_TEST.md) und den Bericht `OPTIMIZATION_REPORT.md` innerhalb des v2-Quellcode-Patches.
