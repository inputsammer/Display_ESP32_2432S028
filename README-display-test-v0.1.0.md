# ESP32-2432S028: erste Display-Testversion

Separate Firmware fuer das Board mit Micro-USB und USB-C, ESP32-D0WD-V3,
4 MB Flash und laut mitgelieferter PDF einem ILI9341-Display.
Die bestehende ESP32-C3-Firmware in `esphome` bleibt unveraendert.

## Version 0.1.0

- Querformat 320 x 240, grosse Stoppuhr in Stunden:Minuten:Sekunden.
- Die Stoppuhr zaehlt nach dem Start automatisch.
- Ein Druck auf BOOT oder eine Beruehrung an beliebiger Stelle setzt sie auf
  null zurueck und startet sie sofort neu. Kein Stoppen in dieser Testversion.
- Touch-Zaehler und rohe Touch-Koordinaten dienen zur Hardwarepruefung.
  Es gibt noch keine praezise Touch-Kalibrierung oder einzelnen Bildschirmtasten.
- Ein Rahmen macht abgeschnittene Bildschirmraender sichtbar.
- Unten muessen die Farbbalken von links nach rechts rot, gruen, blau sein.
- Projektversion und eingebauter Build-Zeitpunkt werden angezeigt.
- Noch kein WLAN, Home Assistant, Webserver, Wetter, DS18B20, Timer oder Deep Sleep.
  Zuerst werden Display und Touch bestaetigt, danach erfolgt die Funktionsuebertragung.

## Pins

| Funktion | GPIO |
|---|---|
| Display SPI CLK / MOSI | 14 / 13 |
| Display CS / DC | 15 / 2 |
| Hintergrundbeleuchtung | 21 |
| Touch SPI CLK / MOSI / MISO | 25 / 32 / 39 |
| Touch CS / IRQ | 33 / 36 |
| BOOT | 0 |

Das sind die dokumentierten Standardpins dieser Boardfamilie, keine aus den
Fotos abgeleitete vollstaendige Schaltungspruefung. Manche Zwei-USB-Varianten
verwenden einen anderen Displaycontroller. Bei weissem Bildschirm die Variante
pruefen, nicht wahllos GPIOs umverdrahten.

Quelle: https://lcdwizard.com/boards/cyd-2432s028-2usb-ili9341

## Build und USB-Installation

Im Ordner `Display_ESP32_2432S028`:

```powershell
python -m esphome compile display.yaml
python -m esphome run display.yaml --device COM5 --no-logs
python -m esphome logs display.yaml --device COM5
```

COM5 ist der bei der Inbetriebnahme erkannte Port; spaeter gegebenenfalls anpassen.
Logs mit Strg+C beenden. Diese Firmware braucht keine `secrets.yaml`.
Ein USB-Flash ersetzt das bisherige Programm des neuen Boards.
Vorher wurde die gesamte Original-Firmware separat als lokales Backup gesichert;
das Backup gehoert nicht in Git. Die Funktion des realen Displays muss nach
dem Flashen am Board bestaetigt werden.

## Funktionsaenderungen

| Datum | Version | Aenderung |
|---|---|---|
| 02.12.2026 | 0.1.0 | Erste separate Hardware-Testversion: grosse Stoppuhr, BOOT-/Touch-Neustart, Rohwertanzeige, Farbbalken und Build-Info. |
