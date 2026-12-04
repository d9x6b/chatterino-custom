# Custom v3 – Stabilität und Netzwerk (Entwicklungszweig)

Status: **in Arbeit, nicht als Windows-Release bestätigt**. Dieser Zweig ist von `main` abgeleitet und verändert den erfolgreichen v2-Quellcode nicht.

## Umsetzung begonnen

- `chatterino2-2.5.6-v3-cache-key.patch` enthält einen **separaten** Zusatzpatch, der nach dem v2-Patch angewendet werden soll.
- **HTTP-Cache-Schlüssel:** Der bisherige Schlüssel berücksichtigt Header-Namen, aber keine Header-Werte. Damit können Antworten mit unterschiedlicher Autorisierung oder Sprachpräferenz denselben Schlüssel erhalten.
- Der neue Schlüssel berücksichtigt URL, HTTP-Methode, Header-Namen **und -Werte** sowie Payload; Felder werden längenpräfixiert und Header sortiert. Ein Versionspräfix trennt den neuen Cache vom bisherigen Dateiformat.
- Drei neue GTest-Regressionstests in `tests/src/NetworkCacheKey.cpp`: unterschiedliche Header-Werte; gleiche Header in unterschiedlicher Reihenfolge; unterschiedliche HTTP-Methoden und Payloads. Die Testdatei wird in `tests/CMakeLists.txt` ergänzt.

## Zweite v3-Korrekturgruppe

- `chatterino2-2.5.6-v3-network-hardening.patch` wird **nach** dem v2-Patch und dem v3-Cache-Key-Patch angewendet.
- Netzwerklogs werden bei URL-Query, Benutzerinformationen, Fragmenten und POST-Payloads entschärft. URL-Pfade werden weiterhin angezeigt und können in Ausnahmefällen selbst vertrauliche Informationen enthalten.
- Abgebrochene Requests (außer dem separat behandelten Timeout-Pfad) lösen jetzt Fehler- und Abschluss-Callbacks aus.
- Zwei weitere Qt-GTest-Testfälle unter `NetworkLogURL.*` decken URL-Bereinigung ab.
- Die gesamte dreistufige Patchfolge wurde auf einer frischen lokalen Kopie der 2.5.6-Quellen mit `git apply --check` geprüft. **Qt-Komponenten und Windows-EXE wurden für v3 noch nicht erfolgreich kompiliert.**

## Reproduzierbarer Windows-Prüfbuild

- Der PR [#1](https://github.com/d9x6b/chatterino-custom/pull/1) bleibt absichtlich im Entwurfsstatus.
- [v3-one-shot-validation.yml](https://github.com/d9x6b/chatterino-custom/actions/workflows/v3-one-shot-validation.yml) ist auf `main` registriert und checkt den festen v3-Commit `6c405d7e814f70889b569274747ef6e77346e805` aus.
- Er führt den **vollen Windows-Build** mit `BUILD_TESTS=ON` aus und filtert die Tests nach `NetworkCacheKey.*:NetworkLogURL.*`.
- **Manueller Start erforderlich**, da über die vorhandene GitHub-Verbindung kein direkter Workflow-Dispatch verfügbar ist und Push-/PR-Ereignisse bisher keinen neuen Lauf ausgelöst haben: GitHub → Actions → `Chatterino v3 - Pinned Windows validation` → `Run workflow` → `main` → bestätigen.
- Nur ein vollständig grüner Build inklusive Tests und Artifact qualifiziert die EXE zum Windows-Praxistest.

## Noch offen (bewusst kein voller Build)

1. **Patchanwendung bereits lokal geprüft:** Original-ZIP 2.5.6 → v2-Patch → v3-Cache-Key-Patch → v3-Netzwerk-Hardening-Patch; alle `git apply --check`-Prüfungen waren erfolgreich.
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
