# Chatterino 2.5.6 Custom – Windows Smoke-Test

## Sicherheit / Testumgebung

- Die Anwendung ist ein **inoffizieller, nicht digital signierter** Build. Der Build ist durch CI bestätigt; ein lokaler Funktionstest steht aus.
- **Testprofil isolieren:** Neben `chatterino.exe` muss eine Datei `modes` (ohne Endung) liegen. Inhalt: genau `portable`. Der Build-Workflow fügt diese Datei ab dem Commit `a148fa6` automatisch hinzu. Bei älteren ZIPs manuell erstellen.
- Bei bestehendem Chatterino vor dem Test ggf. `%APPDATA%\\Chatterino2` sichern. Die neue Testversion muss diesen Ordner im Portable-Modus nicht verändern.
- **Keine** `settings.json`, OAuth-Tokens, Stream-Keys, Cookies oder vollständigen persönlichen Logs in öffentlich sichtbare Issues hochladen.

## Erste Inbetriebnahme

- [ ] ZIP vollständig entpackt, alle DLLs liegen neben bzw. in Unterordnern der EXE
- [ ] `modes` vorhanden und enthält `portable`
- [ ] `chatterino.exe` startet ohne fehlende DLLs oder Fehlermeldungen
- [ ] Nach Start werden `Settings/`, `Cache/` und `Logs/` neben der EXE angelegt
- [ ] Fenster wird korrekt gezeichnet, Eingabefeld reagiert
- [ ] Öffentlichen Twitch-Kanal ohne Anmeldung laden
- [ ] Nachrichten erscheinen und scrollen flüssig
- [ ] Emotes (Twitch, BTTV, FFZ, 7TV) laden; Bilder werden korrekt angezeigt
- [ ] Zwischen mehreren Chats wechseln und Tabs schließen/öffnen
- [ ] Programm schließen und neu starten; eigenes Testprofil bleibt erhalten
- [ ] Streamlink-Qualitätsliste (falls Streamlink installiert) testen
- [ ] Neue Privatmodus-Einstellungen für externe Twitch-/Browser-Links testen

## Stabilität / Leistung

- [ ] Mindestens 15 Minuten in einem chataktiven Kanal geöffnet lassen
- [ ] Speicherverbrauch im Task-Manager nach 1 und 15 Minuten notieren
- [ ] CPU-Wert bei Ruhe und schnellem Scrollen notieren
- [ ] Test bei hoher Nachrichtendichte wiederholen
- [ ] Falls möglich: dieselben Kanäle bei gleicher Fenstergröße in der offiziellen 2.5.6 vergleichen

## Fehlerbericht

**Build:** Commit / GitHub Actions Run  
**Windows:** Version / 64-Bit  
**Problem:**  
**Reproduzierbare Schritte:**  
**Erwartetes Verhalten:**  
**Tatsächliches Verhalten:**  
**Screenshot (ohne sensible Daten):**  
**Crash / Eventlog (bereinigt):**  

## Nächste technische Runde

1. CTest-Regressionssuite separat auf einem passenden CI-Runner kompilieren und ausführen.
2. Fehler bei Nachrichtenverarbeitung/Netzwerkwiederverbindung, EventSub und Plugin-Grenzen prüfen.
3. CPU, RAM und GUI-Frametimes messen, bevor Optimierungen implementiert werden.
4. Nach reproduzierten Befunden gezielte Patches und neue CI-Tests ergänzen.
