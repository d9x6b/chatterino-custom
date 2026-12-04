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

## Dritte v3-Korrekturgruppe: Kanalverwaltung

- `chatterino2-2.5.6-v3-channel-locks.patch` wird **nach** dem Netzwerk-Hardening-Patch angewendet.
- `TwitchIrcServer::forEachChannel` erstellt unter `channelMutex` einen Snapshot der aktiven `shared_ptr`-Kanäle. Die Aufrufer-Callbacks laufen außerhalb der Sperre, um reentrante Zugriffe und Deadlocks zu vermeiden.
- `addGlobalSystemMessage` nutzt ebenfalls die Snapshot-Iteration; `dropSeventvChannel` führt mögliche `unsubscribe`-Callbacks nicht länger innerhalb der Kanallisten-Sperre aus.
- Die Zerstörung eines Kanals synchronisiert das Entfernen seines Eintrags mit der übrigen Kanallisten-Verwaltung.
- Nullprüfungen schützen die 7TV-Iteration vor unerwarteten Nicht-Twitch-Kanälen.
- Der automatische **schnelle Patch-Check** ist unter [v3-fast-patch-check.yml](https://github.com/d9x6b/chatterino-custom/actions/workflows/v3-fast-patch-check.yml) eingerichtet. Der erste Lauf [#47244295279](https://github.com/d9x6b/chatterino-custom/actions/runs/47244295279) war erfolgreich. Er validiert Patch-Reihenfolge und `git diff --check`, **kompiliert aber kein C++**.
- Die Kanal-Sperren-Korrektur ist **nicht** Teil des bereits gestarteten gepinnten Windows-Testbuilds #47242432376. Sie ist für den **nächsten gebündelten** Windows-Build vorgesehen.

## Vierte v3-Korrekturgruppe: Warnungen ohne Ratelimit-Sperre

- `chatterino2-2.5.6-v3-ratelimit-locks.patch` wird **nach** dem Kanal-Sperren-Patch angewendet.
- `TwitchIrcServer::prepareToSend` hält den `lastMessageMutex_` nur für die Ratelimit-Prüfung und das Aktualisieren der Zeitstempel. **Vor** `channel->addSystemMessage` gibt er den Mutex frei, weil die Nachrichtenverarbeitung wiederum andere Sendefunktionen aufrufen könnte.
- Der Patch nutzt `std::unique_lock<std::mutex>`; das Verhalten der beiden vorhandenen Warn- und Rate-Limit-Regeln bleibt erhalten.
- Ein erster Patch mit zu wenig Kontext scheiterte beim schnellen `git apply --check`. Die korrigierte Fassung enthält drei kleine Kontext-Hunks.
- [Schneller v3-Test #47246664893](https://github.com/d9x6b/chatterino-custom/actions/runs/47246664893): **erfolgreich**, inklusive **fünf Patch-Hash-Prüfungen** und sequentieller Patch-Anwendung.
- **Noch keine C++-Kompilierung dieser Änderung oder dazugehöriger Laufzeittest.** Der bislang laufende gepinnte v3-Windows-Build #47242432376 prüft weiterhin nur den früheren Code-Stand.

## Prüfsummen-Kontrolle und Build-Status (4. Dezember 2026)

- Die Windows-PR-Prüfung [#47244302395](https://github.com/d9x6b/chatterino-custom/actions/runs/47244302395) schlug **vor der Kompilierung** fehl: Der erwartete SHA-256-Digest für `v3-channel-locks.patch` stimmte nicht mit der tatsächlich ausgecheckten Patchdatei überein. Das war eine veraltete Prüfsumme im Workflow, kein Code-Compile-Fehler.
- Der SHA-256-Digest wurde auf den vom Windows-Runner gemeldeten Wert `af6c5d2b2196ada72f40e5593cfba6b65d41180da74f5b675b57103c7617a5f0` korrigiert.
- Der Schnelltest validiert jetzt auch die **Hash-Werte sämtlicher vier Patches** und prüft, dass der Windows-Workflow diese Digests verwendet. [Erweiterter Schnelltest #47245888740](https://github.com/d9x6b/chatterino-custom/actions/runs/47245888740) war erfolgreich.
- Der gepinnte v3-Windows-Lauf [#47242432376](https://github.com/d9x6b/chatterino-custom/actions/runs/47242432376) enthält die ersten drei Patches; der Channel-Lock-Zusatzpatch ist noch nicht enthalten und wird erst nach gezielter Prüfung gemeinsam gebaut.
- Der große Windows-Release-Workflow wurde auf **manuelle Auslösung** umgestellt; damit erzeugen Updates am offenen PR keine weiteren automatisch gestarteten Vollbuilds.

## Reproduzierbarer Windows-Prüfbuild

- Der PR [#1](https://github.com/d9x6b/chatterino-custom/pull/1) bleibt absichtlich im Entwurfsstatus.
- [v3-one-shot-validation.yml](https://github.com/d9x6b/chatterino-custom/actions/workflows/v3-one-shot-validation.yml) ist auf `main` registriert und checkt den festen v3-Commit `6c405d7e814f70889b569274747ef6e77346e805` aus.
- Er führt den **vollen Windows-Build** mit `BUILD_TESTS=ON` aus und filtert die Tests nach `NetworkCacheKey.*:NetworkLogURL.*`.
- Der gepinnte v3-Windows-Prüflauf [#47242432376](https://github.com/d9x6b/chatterino-custom/actions/runs/47242432376) wurde gestartet. Ein erfolgreicher Abschluss ist noch nicht bestätigt.
- Nur ein vollständig grüner Build inklusive Tests und Artifact qualifiziert die EXE zum Windows-Praxistest.

## Noch offen (bewusst kein voller Build)

1. **Patchanwendung bestätigt:** Original-ZIP 2.5.6 → v2-Patch → v3-Cache-Key-Patch → v3-Netzwerk-Hardening-Patch → v3-Kanal-Sperren-Patch → v3-Ratelimit-Sperren-Patch; automatisches `git apply --check` und SHA-256-Abgleich erfolgreich.
2. **Tests bauen und ausführen**, wenn die v3-Änderungen gebündelt wurden. Grüne v2-Builds bestätigen diesen neuen Patch noch nicht.
3. Netzwerk-Timeouts, asynchrone Callback-Lebensdauer, Cachefehler und IRC-Reconnect-Pfade gezielt untersuchen.
4. V3-Patches erst nach Review und erfolgreicher CI als produktive Windows-EXE veröffentlichen.

## Build-Strategie

- `main` bleibt auf der zuletzt erfolgreich gebauten v2-Konfiguration.
- Änderungen werden auf `dev/v3-stability` gesammelt, statt nach jedem Commit eine vollständige Windows-EXE zu bauen.
- Der große Windows-Workflow startet nur über **Actions → Run workflow**. Pull-Request-Updates lösen keine zusätzlichen v3-Vollbuilds mehr aus. Der neue Linux-Patch-Check läuft dagegen automatisch bei Patch-Änderungen auf dem Entwicklungszweig.
- Die Infrastruktur unterstützt Qt-Cache, Conan-Cache und MSVC-sccache; die Wirksamkeit der beiden neuen Caches wird beim nächsten vollständigen Lauf geprüft.
- Bei dringenden Sicherheitskorrekturen darf ein außerplanmäßiger Build stattfinden.

Keine unbereinigten OAuth-Tokens, URLs mit Geheimnissen oder persönlichen Logdateien in öffentliche CI-Logs/Issues schreiben.
