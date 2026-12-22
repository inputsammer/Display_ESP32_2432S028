# ESP32-2432S028: Touch-Menue und Stoppuhr

Separate ESPHome-Firmware **0.6.1** fuer das Zwei-USB-Board mit
ESP32-D0WD-V3, 4 MB Flash, ILI9341 und XPT2046. Querformat 320 x 240.
Die ESP32-C3- und historischen MicroPython-Projekte werden nicht veraendert.

Das Hauptmenue verwendet neun selbst gezeichnete Icons fuer die acht Funktionen
und die Systeminfo. Funktionsseiten verwenden farbige Karten und klarere
Bedienelemente. Die Systeminfo zeigt Firmware-/Build-Version, ESPHome-Version,
CPU-Takt, freien und minimalen Heap, groessten freien Heap-Block, Laufzeit,
Reset-Grund und 4 MB physische Flash-Groesse.

Die Firmware misst keine CPU-Auslastung; deshalb zeigt die Info-Seite dafuer
korrekt **nicht verfuegbar** statt einer erfundenen Prozentzahl. RAM-Werte
beschreiben den ESPHome-Heap, nicht den gesamten physischen RAM. Die Flash-
Anzeige nennt nur die konfigurierte Gesamtgroesse, nicht den belegten Anteil.

Die am realen Display bestaetigte Testversion **0.1.0** bleibt unveraendert
in `display-test-v0.1.0.yaml`; ihre Dokumentation steht in
`README-display-test-v0.1.0.md`. Sie braucht weder WLAN noch Secrets.
Das vollstaendige Originalbackup wird separat lokal aufbewahrt, nicht im Git.

## Bedienung

Beim ersten Start werden vier Touch-Punkte eingerichtet, danach erscheint
das Hauptmenue mit neun Icon-Kacheln in einem 3-x-3-Raster. Bei vorhandener
Kalibrierung startet das Geraet direkt im Menue. Timer und Stoppuhr starten
**nicht automatisch**.
Das dunkle Instrumentenlayout uebernimmt die bestaetigten Farben und Fonts
des Displaytests; grosse Messwerte, tuerkise Aktionen und orange Warnungen.

| Menue | Anzeige und Touch-Aktion |
|---|---|
| Stoppuhr | Stunden:Minuten:Sekunden; **Auf null + starten** setzt zurueck und laeuft sofort los. Kein Stop-/Pausemodus. |
| Timer | Restzeit, Status und gespeicherte Dauer. **- 1 s / + 1 s** begrenzen auf 1..600 s; **Start** beginnt sofort neu, **Abbruch** beendet und quittiert. |
| Temperatur | Ein DS18B20, wenn explizit konfiguriert; sonst **Kein Sensorwert**. **Messung aktualisieren** liest den optionalen Sensor oder meldet fehlende Konfiguration im Log. |
| Datum / Uhrzeit | NTP, Datum und Uhrzeit mit Sekunden, Europe/Berlin inklusive Sommerzeit. Ohne Synchronisation **Warte auf NTP**. |
| Wetter Landshut | Open-Meteo fuer 48.5372 / 12.1518; Temperatur, Wettertext, Lade-/Fehlerstatus und **Aktualisieren**. |
| Netzwerk | Tatsaechliche IP-Adresse, WLAN-SSID und DNS-Server. Vollstaendige Werte auch in HA/Web. |
| Display | Firmware-Version mit Buildsuffix, **Touch neu kalibrieren**, **Display 180 Grad drehen**. |
| Ruhezustand | Bestaetigungsseite; erst **Jetzt schlafen** beendet Timer/Stoppuhr und schaltet nach 3 s Beleuchtung und Geraet aus. |
| Systeminfo | Firmware-Version und Buildzeit, ESPHome-Version, CPU-Takt, CPU-Last-Hinweis, Heap-Messwerte, Laufzeit, Reset-Grund und Flash-Gesamtgroesse. |

**Menue** oben rechts kehrt von jeder Funktionsseite zurueck. Timer und
Stoppuhr laufen beim Seitenwechsel weiter. Ein laufender oder fertiger Timer
wird auch oben im Hauptmenue signalisiert. Es werden **keine** C3-LED-Pins,
externen LEDs, Summer oder weitere verdrahtete Peripherie angenommen.
Der Timerindikator ist auf diesem Board die Anzeige, nicht die RGB-LED.

**BOOT (GPIO0)**: kurz auf der Stoppuhrseite = auf null + starten;
kurz auf anderen Seiten = Hauptmenue. Mindestens 2 s halten startet die
Touch-Kalibrierung erneut. Kurzdruck waehrend der Kalibrierung wird ignoriert.
BOOT nicht waehrend Reset/Power-on halten: GPIO0 ist auch ein Boot-Strapping-Pin.

## Gefuehrte Touch-Kalibrierung

Die XPT2046-Rohwerte werden mit einer affinen Abbildung umgerechnet; feste,
unbestaetigte Kalibriergrenzen werden **nicht** als navigierbare Werte verwendet.

1. Nacheinander die Kreuze **oben links, oben rechts, unten links** antippen.
   Nach jedem Punkt den Finger/Stift vollstaendig abheben.
2. Das vierte Kreuz **unten rechts** prueft die Abbildung. Maximal **18 Pixel**
   Abstand vom Sollpunkt; bei ungueltigen/zu aehnlichen Punkten oder groesserer
   Abweichung beginnt die Eingabe mit einer Fehlermeldung erneut.
3. Erst nach erfolgreicher Pruefung wird das Menue freigegeben. Die sechs
   Koeffizienten und der Gueltigkeitsstatus bleiben im Flash gespeichert.

Die Kalibrierung erfolgt immer in 90-Grad-Querformat. Der 180-Grad-Schalter
dreht danach **Anzeige und Touch-Ziele gemeinsam** und wird ebenfalls gespeichert.
Waehrend der Kalibrierung ist Einschalten der Drehung gesperrt. Nach Aenderungen
an Kalibrierung, Timerdauer oder Drehung vor einem Reset mindestens **5 s** warten.

Die vierte Punktpruefung ist ein Plausibilitaetstest, keine Vermessung der
gesamten Touchflaeche. Echte Treffgenauigkeit, Randbedienung und gedrehte
Navigation muessen am Panel bestaetigt werden. BOOT-Langdruck und der
HA-/Web-Button **Touch kalibrieren** sind die Wiederherstellungswege.

## Einrichtung, Pins und optionaler DS18B20

| Funktion | GPIO |
|---|---|
| Display CLK / MOSI / CS / DC | 14 / 13 / 15 / 2 |
| Hintergrundbeleuchtung | 21 |
| Touch CLK / MOSI / MISO / CS / IRQ | 25 / 32 / 39 / 33 / 36 |
| BOOT | 0 |
| RGB-LEDs des Boards, nicht verwendet | 4 / 16 / 17 |

Displayparameter der funktionierenden Testversion: MIPI SPI ILI9341,
240 x 320, Rotation 90 (optional 270), BGR, keine Inversion,
20 MHz SPI, 8 Bit Farbe, voller Framebuffer. Keine C3-Pins uebertragen.

Boardfamilie: https://lcdwizard.com/boards/cyd-2432s028-2usb-ili9341
Die Displaypins wurden mit 0.1.0 praktisch erprobt; daraus folgt keine
Pruefung beliebiger Zusatzanschluesse.

**DS18B20 (ab 0.4.1) ist fest auf GPIO27 (Stecker CN1) konfiguriert.** Anschluss: VDD an 3,3 V, GND an GND, Data an GPIO27, 4,7 kOhm Pull-up zwischen Data und 3,3 V. Die folgenden Hinweise zur optionalen Einbindung gelten nur noch als Hintergrund.

**Frueher: DS18B20 im Standardbuild deaktiviert.** GPIO4/16/17 sind keine freien
Sensorpins. Es wird absichtlich kein unbestaetigter Ersatzpin vorgeschlagen.
Erst nach Pruefung von Schaltplan, herausgefuehrtem Anschluss und tatsaechlicher
Verdrahtung einen freien GPIO einsetzen:

```yaml
substitutions:
  ds18b20_pin: GPIO_VERIFIZIERTEN_PIN_EINTRAGEN

packages:
  temperature: !include ds18b20.optional.yaml
```

Das Beispiel muss mit einem realen GPIO ersetzt werden und ist so nicht
kompilierbar. Ein Sensor: VDD an 3,3 V, GND an GND, Data an den verifizierten
GPIO, 4,7 kOhm Pull-up zwischen Data und 3,3 V. Das optionale Paket publiziert
den Wert alle 10 s an die vorhandene Entitaet **Temperatur** und aktiviert die
Messaktion. Keine Parasitenspeisung und kein angeschlossener Sensor angenommen.

## WLAN, Home Assistant, Web und OTA

`secrets.yaml.example` nach `secrets.yaml` kopieren und alle Platzhalter ersetzen.
Erforderlich: `wifi_ssid`, `wifi_password`, `api_key`, `display_ap_ssid`,
`ap_password`, `ota_password`, `web_username`, `web_password`.
Der API-Schluessel ist Base64-kodiert mit 32 Bytes; AP-Passwort mindestens 8 Zeichen.
Nichtleere Web-Zugangsdaten und eindeutige lange Passwoerter verwenden.
Die lokale Einrichtung uebernimmt die vorhandenen WLAN-/API-/Web-Zugangsdaten,
verwendet einen separaten AP-Namen und initial das AP-Passwort fuer OTA.

**Secrets, BIN-Dateien und Build-Artefakte enthalten Zugangsdaten und werden
nicht veroeffentlicht.** `.gitignore` schliesst sie aus. Der Fallback-AP und
Captive Portal dienen zur WLAN-Einrichtung; das ist kein vollstaendig
passwortgeschuetztes Verwaltungsportal.

HA: ESPHome-Integration mit `esp32-display-test.local` oder IP, Port 6053 und
`api_key`. Die API ist verschluesselt. Ohne HA oder WLAN funktioniert das
lokale Menue weiter; keine periodischen Neustarts wegen fehlender Verbindung.
Im Deep Sleep sind Netzwerk, Web und HA nicht verfuegbar.

Web: `http://<IP>/`, Benutzername/Passwort aus den Secrets. HTTP Basic
Authentication schuetzt auch Steuerbefehle. **HTTP ist nicht verschluesselt**:
nur vertrauenswuerdiges Heimnetz, keine Internet-Portfreigabe. Die Weboberflaeche
laedt ESPHomes JavaScript von `oi.esphome.io`; HA ist davon unabhaengig.
Falls ein verwalteter Browser Basic-Login blockiert, HA verwenden, keine
Firmenrichtlinien umgehen. Natives OTA verwendet `ota_password`.

| Bereich | HA-/Web-Entitaeten |
|---|---|
| Timer | Timer Dauer (gespeichert), Timer Restzeit, Timer laeuft, Timer fertig, Timer starten, Timer abbrechen |
| Stoppuhr | Stoppuhr (Sekunden), Stoppuhr neu starten |
| Temperatur / Wetter | Temperatur, Wetter Temperatur, Wetter Text, Wetter Status, Wetter aktualisieren |
| Bedienung | Menue anzeigen, Touch kalibrieren, Touch kalibriert, Display gedreht, Hintergrundbeleuchtung, Deep Sleep, Neustart |
| Diagnose | Status, Laufzeit, WLAN Signal, IP-Adresse, WLAN SSID, DNS-Server, Reset-Grund, Firmware Projekt, Firmware Version, Firmware Build, ESPHome Version |

**Firmware Version** hat das Format `0.6.1+JJJJMMTT.HHMM`. Der Zusatz stammt
aus `App.get_build_time_string()` der kompilierten Firmware, **nicht** von
NTP, Resetzeit oder der aktuellen Anzeigezeit. **Firmware Build** zeigt denselben
eingebetteten Zeitpunkt mit Sekunden und Offset. Builds innerhalb einer Minute
koennen denselben Kurzsuffix haben.

## Wetter, Reaktionszeit und Deep Sleep

Open-Meteo wird nach NTP-Synchronisation, alle 15 Minuten und per Aktion
abgefragt. HTTPS-Zertifikate werden geprueft. Ein eigener FreeRTOS-Worker
uebernimmt DNS/TLS/HTTP, eine Queue uebergibt das Ergebnis an den ESPHome-Loop.
Kein blockierender HTTP-Abruf im Touch-Handler; hoechstens ein Abruf gleichzeitig.
HTTP-, Speicher-, Groessen- und JSON-Fehler werden sichtbar und im Log gemeldet.
Ein alter Wert bleibt bei Abruffehlern erhalten und wird als **alter Wert**
gekennzeichnet. Antworten sind auf 2048 Bytes begrenzt.

Der Bildschirm wird nur bei Aenderungen oder einmal pro Sekunde auf laufenden
Zeitseiten neu gezeichnet, nicht staendig alle 100 ms. Die Timerpruefung
erfolgt alle 100 ms mit ueberlaufsicherem Vergleich und nichtnegativer Restzeit.
Ein Frame benoetigte in der Testversion etwa 120 ms; Touchbedienung bleibt
von dieser begrenzten Zeichenzeit abhaengig.
Die lokale Kopie von ESPHomes XPT2046-Treiber verwendet eine
angepasster IRQ-Initialisierung: GPIO36 wird als reiner Eingang betrieben,
da dieser ESP32-Pin keinen internen Pull-up besitzt. SPI- und Touchauswertung
bleiben unveraendert; installierte ESPHome-Quellen werden nicht veraendert.
Quelle: ESPHome 2026.6.5, `esphome/components/xpt2046`. Die Original-Lizenz
steht in `components\xpt2046\LICENSE` (C++ GPLv3, Python MIT); die lokale
C++-Aenderung ist dort im Quelltext als Modifikation gekennzeichnet.
Die ESPHome-Meldung **Touch Polling Stopped** ist beim aktivierten IRQ
erwartet; sie meldet den Wechsel von Polling auf Interruptbetrieb.

Deep Sleep ist bewusst **ohne zusaetzlichen Wake-GPIO** konfiguriert.
Aufwecken ausschliesslich per **RESET oder Strom aus/an**. BOOT und Touch
sind nicht als Wakequelle eingerichtet. Nach dem Aufwecken startet das
Menue neu; laufende Timer/Stoppuhr werden nicht fortgesetzt.

## Build, Pruefung und USB-Installation

ESPHome **2026.6.5**, ESP-IDF, im Projektordner:

```powershell
python -m esphome config display.yaml
python -m esphome compile display.yaml
python -m esphome upload display.yaml --device COM5
python -m esphome logs display.yaml --device COM5
```

`config` kann expandierte Secrets anzeigen; Ausgaben nicht veroeffentlichen.
COM5 wurde fuer dieses neue ESP32-Board bestaetigt. Vor spaeteren Uploads
den Port erneut zuordnen; nicht versehentlich das ESP32-C3-Board flashen.
Der Ordnername des Builds bleibt aus Kompatibilitaet
`.esphome\build\esp32-display-test\.pioenvs\esp32-display-test`.
Fuer OTA denselben Build mit `--device <IP>` hochladen.

Fallback:

```powershell
python -m esphome run display-test-v0.1.0.yaml --device COM5 --no-logs
```

Fallback und Hauptfirmware haben dieselbe Geraetekennung, damit kein zweites
HA-Geraet entsteht. Die Fallbackversion ist rein lokal und bietet keine HA-API.

Portable C++-Tests in `tests\test_ui.cpp` pruefen die tatsaechliche
Kalibrier-/Hitbox-Implementierung mit **synthetischen**, nicht gemessenen
Touchwerten: alle neun Menueziele, Menueabstaende, Aktionen,
Achsentausch/Spiegelung, Fehlkalibrierung, Drehung, Sleep-Sperre und
Entprellung. Mit einem vorhandenen
nativen C++17-Compiler kompilieren und das erzeugte Programm ausfuehren.
Diese Tests ersetzen keine Touchpruefung am realen Display.

### Nachgewiesener Hardwarestand

Am 02.12.2026 wurde **0.2.1+20261202.2348** mit ESPHome 2026.6.5 gebaut
und auf dem bestaetigten ESP32-D0WD-V3 ueber COM5 geschrieben; Flash-Hashes
wurden verifiziert. Serielle Logs bestaetigen erfolgreichen Boot ohne den
GPIO36-Pull-up-Fehler, reale Touch-Menuewechsel und Stoppuhr-Neustarts.
Die gespeicherte Kalibrierung meldet nach Reset **ON**. Open-Meteo lieferte
-1,8 C / Nebel; native Touchtests und ein authentifizierter 2-Sekunden-Timer
(Start, Ablauf, Restzeit 0, Quittierung) waren erfolgreich. Unangemeldete
Webseiten- und Steuerzugriffe lieferten HTTP 401. Beim vorherigen Stand 0.2.0
wurden ausserdem Timer-Touchaktionen, Deep Sleep und anschliessender Reset
in den seriellen Logs beobachtet.

Ein Displayframe dauerte im realen Log etwa 137..149 ms. Nicht allein aus
Logs bestaetigt sind die vollstaendige visuelle Darstellung, Treffgenauigkeit
an allen Raendern, gedrehte Touch-Navigation und die Einbindung in eine
tatsaechliche HA-Instanz. DS18B20 bleibt mangels bestaetigter Verdrahtung
deaktiviert. Keine Logs, Zugangsdaten oder Firmwaredateien liegen im Git.

## Funktionsaenderungen

| Datum | Version | Aenderung |
|---|---|---|
| 03.12.2026 | 0.2.2 | Icon-Menue im 3-x-3-Raster, ueberarbeitete Kartenansicht, Systeminfo mit ESPHome-Diagnosewerten. Konfiguration, Build und native Touchtests erfolgreich; CPU-Last bleibt als nicht verfuegbar gekennzeichnet. Noch nicht auf Hardware geprueft oder geflasht. |
| 02.12.2026 | 0.2.1 | Nach Hardwarepruefung IRQ36 ohne unzulaessigen internen Pull-up initialisiert; interruptgesteuertes Touch ohne explizites Pollingintervall. Native Tests einschliesslich exakter 18-Pixel-Grenze. |
| 02.12.2026 | 0.2.0 | Achtseitiges Touch-Hauptmenue; gefuehrte, gespeicherte Vierpunkt-Kalibrierung; Stoppuhr, gespeicherter Timer, Uhr/Datum, asynchrones Wetter, Netzwerk, Drehung, Sleep-Bestaetigung, HA/Web/OTA und optionale DS18B20-Anbindung. 0.1.0 unveraendert als Fallback gesichert. |
| 02.12.2026 | 0.1.0 | Bestaetigter separater Displaytest: grosse Stoppuhr, BOOT-/Touch-Neustart, Rohwerte, Farbbalken und Build-Info. |
| 03.12.2026 | 0.3.0 | Einstellungen als HA-Entitaeten: Helligkeit (5-100 %), Auto-Helligkeit ueber den LDR (GPIO34, Annahme: hoher Wert = dunkel, mit Sensor *Umgebungslicht (LDR)* pruefen) und Abdunkeln nach Inaktivitaet (0 = aus; Touch weckt). Build erfolgreich; noch nicht auf Hardware geprueft. |
| 03.12.2026 | 0.4.0 | Seite *Display* mit Einstellungen am Bildschirm: Helligkeit -/+ (5 %-Schritte), Auto-Helligkeit ein/aus, Abdunkeln (Aus/15/30/60/120/300 s), Kalibrierung und Drehung. LDR-Grenzen 0,15 V hell / 1,6 V dunkel. Native Touchtests und OTA-Update erfolgreich; Bedienung am Geraet noch nicht bestaetigt. |
| 22.12.2026 | 0.5.0-0.5.1 | Deep Sleep: nach Abdunkeln plus Ruhezeit (Standard 300 s), Timer-Aufwachen (Standard 15 min), Touch-Wake (GPIO36, ungetestet), Backlight-Hold. Seite *Schlaf* am Display. |
| 23.12.2026 | 0.6.0-0.6.1 | Seiten *Abfallkalender* (Restmuell, Gelber Sack, Papier) und *Rollos* (Auf/Zu, Alle). Menue zweiseitig (1/2): Seite 1 Datum, Stoppuhr, Timer / Wetter, Temperatur, Ruhezustand / Abfall, Rollo, Display; Seite 2 Systeminfo, Netzwerk. In HA muss beim Geraet "Home-Assistant-Aktionen erlauben" aktiviert sein. |
