# Custom v3 – Stabilität und Netzwerk (Entwicklungszweig)

Status: **in Arbeit, nicht als Windows-Release bestätigt**. Dieser Zweig ist von `main` abgeleitet und verändert den erfolgreichen v2-Quellcode nicht.

## Umsetzung begonnen

- `chatterino2-2.5.6-v3-cache-key.patch` enthält einen **separaten** Zusatzpatch, der nach dem v2-Patch angewendet werden soll.
- **HTTP-Cache-Schlüssel:** Der bisherige Schlüssel berücksichtigt Header-Namen, aber keine Header-Werte. Damit können Antworten mit unterschiedlicher Autorisierung oder Sprachpräferenz denselben Schlüssel erhalten.
- Der neue Schlüssel berücksichtigt URL, HTTP-Methode, Header-Namen **und -Werte** sowie Payload; Felder werden längenpräfixiert und Header sortiert. Ein Versionspräfix trennt den neuen Cache vom bisherigen Dateiformat.
- Drei neue GTest-Regressionstests in `tests/src/NetworkCacheKey.cpp`: unterschiedliche Header-Werte; gleiche Header in unterschiedlicher Reihenfolge; unterschiedliche HTTP-Methoden und Payloads. Die Testdatei wird in `tests/CMakeLists.txt` ergänzt.

## Noch offen (bewusst kein voller Build)

1. **Patchanwendung bereits lokal geprüft:** Original-ZIP 2.5.6 → v2-Patch → v3-Cache-Key-Patch; beide `git apply --check`-Prüfungen waren erfolgreich.
2. **Tests bauen und ausführen**, wenn die v3-Änderungen gebündelt wurden. Grüne v2-Builds bestätigen diesen neuen Patch noch nicht.
3. Netzwerk-Timeouts, asynchrone Callback-Lebensdauer, Cachefehler und IRC-Reconnect-Pfade gezielt untersuchen.
4. V3-Patches erst nach Review und erfolgreicher CI als produktive Windows-EXE veröffentlichen.

## Build-Strategie

- `main` bleibt auf der zuletzt erfolgreich gebauten v2-Konfiguration.
- Änderungen werden auf `dev/v3-stability` gesammelt, statt nach jedem Commit eine vollständige Windows-EXE zu bauen.
- Der Windows-Workflow startet automatisch nur bei Änderungen an seiner eigenen YAML-Datei auf `main`; sonst über **Actions → Run workflow**.
- Die Infrastruktur unterstützt Qt-Cache, Conan-Cache und MSVC-sccache; die Wirksamkeit der beiden neuen Caches wird beim nächsten vollständigen Lauf geprüft.
- Bei dringenden Sicherheitskorrekturen darf ein außerplanmäßiger Build stattfinden.

Keine unbereinigten OAuth-Tokens, URLs mit Geheimnissen oder persönlichen Logdateien in öffentliche CI-Logs/Issues schreiben.
