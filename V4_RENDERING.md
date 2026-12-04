# Chatterino Custom v4 – Rendering & Emotes

**Status: implementierter Entwicklungsstand, noch nicht als Windows-EXE freigegeben.**

Dieser Zweig `dev/v4-rendering` basiert auf `dev/v3-stability`. Er enthält **keine Änderungen an `main` oder dem aktuellen v3-Entwicklungszweig**. Der Benutzer kann v3 unabhängig testen.

## Implementiert

### 1. Viewport-basierte Nachrichtenpuffer-Verwaltung
Dateien: `src/widgets/helper/ChannelView.cpp`, `ChannelView.hpp`

Die ursprüngliche `drawMessages()`-Funktion läuft bei jedem Repaint über alle gespeicherten Nachrichten ab der aktuellen Scrollposition, um zuvor sichtbare Layouts aus dem Set zu entfernen. Bei langen Chatverläufen kostet dies Arbeit proportional zur Resthistorie; auch GIF-Repaints können diesen Pfad auslösen.

Die v4-Implementierung verwendet **zwei wiederverwendbare Mengen** (`messagesOnScreen_` und `nextVisibleMessages_`) und aktualisiert nur Layouts zwischen dem Start und dem Ende des aktuellen Viewports. Nur Puffer, die den sichtbaren Bereich verlassen, werden freigegeben. Die Mengen werden per `swap` getauscht, damit ihre Buckets für nachfolgende Frames erhalten bleiben.

Erwartete Komplexität für diese Verwaltung: statt O(verbleibender Nachrichtenhistorie) nun O(sichtbare Nachrichten + zuvor sichtbare Nachrichten), ohne regelmäßige neue Set-Allokationen. Dies ist eine **Analyse des Codes, keine gemessene Zeitersparnis**.

### 2. Animationskandidaten bei Layout erfassen
Dateien: `src/messages/layouts/MessageLayoutContainer.cpp`, `.hpp`

`paintAnimatedElements()` ruft bisher `paintAnimated` für jedes Element auf, auch für Text und Kurven, die nie Animation zeichnen. Nach dem Layout merken wir uns nur `ImageLayoutElement` und `LayeredImageLayoutElement` (einschließlich davon abgeleiteter Bildklassen).

Bildkandidaten bleiben enthalten, auch wenn Bilder zum Layout-Zeitpunkt noch nicht geladen sind. Vor einem Relayout wird der nicht-besitzende Index geleert, um ungültige Zeiger zu vermeiden. Textnachrichten allokieren keinen zusätzlichen Indexspeicher.

Erwarteter Effekt: weniger virtuelle Funktionsaufrufe bei jedem Animationsframe, besonders bei langen reinen Textnachrichten.

### 3. Unsichtbare Tabs nicht animiert neu zeichnen
Datei: `src/widgets/helper/ChannelView.cpp`

`gifRepaintRequested` löst bei nicht sichtbaren `ChannelView`-Widgets keine `queueUpdate`-Anfrage mehr aus. Beim erneuten Anzeigen greift die normale Qt-Show-/Paint-Logik.

### 4. Regressionstests
Datei: `tests/src/MessageLayoutContainer.cpp`

Die vorhandenen parametrisierten RTL-/LTR-Layoutfälle prüfen zusätzlich die Reihenfolge und Vollständigkeit des Animationskandidaten-Index sowie dessen Leerung beim erneuten Layout.

## Validierung

- Vollständige Patch-Reihenfolge: Original Chatterino **v2.5.6** → v2-Audit-Patch → v3-Cache-Key → v3-Network-Hardening → v3-Channel-Locks → v3-Ratelimit-Locks → **v4-Rendering-Patch**.
- [GitHub v4 Schnellprüfung #47247812413](https://github.com/d9x6b/chatterino-custom/actions/runs/47247812413): **erfolgreich**, Patches sequentiell angewendet, `git diff --check` und Quellcode-Anker geprüft.
- **Noch offen:** Windows-Kompilierung unter MSVC/Qt, Ausführung der C++-Regressionstests und UI-Praxistest.

## Reihenfolge vor Freigabe

1. Den laufenden gepinnten v3-Windows-Build auswerten. Ein Fehler dort muss im gemeinsamen v3-Unterbau korrigiert werden.
2. **Einen** gebündelten v4-Windows-Build mit `BUILD_TESTS=ON` für den vollständigen Quellcode ausführen.
3. `MessageLayoutContainer/MessageLayoutContainerTest.RtlReordering/*` und die v3-Netzwerktests ausführen; zusätzlich das Starten der portablen Anwendung prüfen.
4. Mit gleichen Chats auf visuelle Regressionen testen: schnelles Scrollen, neue Nachrichten, pausierte Chats, große Historie, animierte sowie statische und geschichtete Emotes, Kanalwechsel, versteckte und wieder eingeblendete Tabs.
5. Erst nach grünen Ergebnissen und eigenem Praxistest die Änderung für eine Freigabe vorsehen. Keine Leistungsprozente versprechen, solange sie nicht gemessen sind.

**Hinweis:** Diese Änderungen sollen am Bildaufbau ansetzen, nicht Animationen künstlich reduzieren oder Funktionalität abschalten. Der Repaint-Pfad ist komplex; alle Aussagen über tatsächliche Performancegewinne stehen bis zum Windows- und Praxistest unter Vorbehalt.
