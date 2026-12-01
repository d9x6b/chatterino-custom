# Chatterino 2.5.6 – Custom Windows Build

Dieses Repository erstellt eine portable Windows-x64-Version von Chatterino 2.5.6 mit einem gezielten Code-Patch.

Der Quellcode wird während des Builds aus dem offiziellen Repository `Chatterino/chatterino2` inklusive Submodulen geladen und mit `chatterino2-2.5.6-audit.patch` angepasst.

## Download der EXE

Unter **Actions → Chatterino 2.5.6 - Custom Windows Portable** einen erfolgreichen Lauf öffnen und das Artifact `Chatterino-2.5.6-Custom-Windows-x64` herunterladen. Nach dem Entpacken befindet sich `chatterino.exe` im Ordner `Chatterino2`.

Die bereitgestellte Fassung ist **inoffiziell, nicht digital signiert** und Änderungen sind bis zum erfolgreichen Build und Laufzeittest nicht vollständig validiert.

Siehe `ANLEITUNG.txt` und den Workflow unter `.github/workflows/`.
