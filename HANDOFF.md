# Uebergabe fuer die Weiterentwicklung

Dieses Repository enthaelt die separate ESPHome-Firmware fuer das
ESP32-2432S028-Farbdisplay mit Touch. Diese Datei vermittelt einer neuen
KI den Arbeitsstand und die naechsten Benutzerwuensche ohne Chatverlauf.
Technik, Pins, Einrichtung, Bedienung und Hardwarebelege stehen im
[README](README.md); diese Angaben dort pflegen, nicht hier duplizieren.

## Aktueller Stand

Die Hauptfirmware ist `display.yaml`, Version **0.2.2**. Die Software hat jetzt
ein 3-x-3-Icon-Menue mit den acht Funktionen und einer Systeminfo-Seite. Die
Funktionsseiten wurden mit farbigen Karten und Bedienelementen ueberarbeitet.
ESPHome-Konfiguration, Firmware-Build und native Touchtests bestehen. Am Display
ist 0.2.2 noch nicht geprueft; 0.2.1 bleibt der zuletzt auf Hardware bestaetigte
Stand.

| Datei | Aufgabe |
|---|---|
| `display.yaml` | Hardwarekonfiguration, Entitaeten, Aktionen und Bildschirmdarstellung |
| `components/display_ui/display_ui.h` | Seitenzustand, Touch-Kalibrierung, Trefferbereiche und Aktionszuordnung |
| `components/display_weather/` | Nicht blockierender Wetterabruf im Hintergrund |
| `components/xpt2046/` | Lizenzierte ESPHome-Treiberkopie mit gezielter GPIO36-Korrektur |
| `tests/test_ui.cpp` | Native Tests der tatsaechlichen Touch-/Menue-Logik |
| `ds18b20.optional.yaml` | Optionale Sensoranbindung erst nach bestaetigter Verdrahtung |
| `display-test-v0.1.0.yaml` | Unveraenderter, optisch vom Benutzer bevorzugter Displaytest |
| `secrets.yaml.example` | Platzhalter fuer die rein lokale Einrichtung |

## Systeminfo: Messgrenzen

Die Seite zeigt Firmware-Version/Buildzeit, ESPHome-Version, CPU-Takt,
freien und minimalen Heap, groessten freien Heap-Block, Laufzeit, Reset-Grund
und die konfigurierte Flash-Gesamtgroesse von 4 MB. Die CPU-Auslastung wird
nicht gemessen und erscheint deshalb als nicht verfuegbar. Heap-Werte sind
keine prozentuale Auslastung des gesamten RAM; die Flash-Anzeige behauptet
keine Messung des belegten Flashs. Keine Werte dazu erfinden.

Vor einem Hardwareeinsatz zuerst ESPHome-Konfiguration und Build pruefen.
Danach Icons, Touchziele und alle Seiten am Panel optisch und funktional
testen, einschliesslich 180-Grad-Drehung. 0.2.2 wurde nicht geflasht.

## Grenzen und Abschluss

- Nur dieses Displayprojekt bearbeiten; keine ESP32-C3- oder historischen
  MicroPython-Quellen aendern. Den Test-Fallback unveraendert erhalten.
- Lokale Secrets und Firmware-BINs enthalten Zugangsdaten. Weder diese noch
  Buildverzeichnisse, Originalbackups, Logs oder persoenliche Rechnerpfade
  ins Git aufnehmen. Das Repository ist derzeit oeffentlich.
- DS18B20 hat keinen bestaetigten Anschluss. Keine freien GPIOs oder
  angeschlossenen Sensoren erfinden; das optionale Paket nicht blind aktivieren.
- Neue Sitzungen uebernehmen keine pauschale Freigabe zum Committen, Pushen
  oder Flashen aus dieser Datei. Den aktuellen Benutzerauftrag beachten.
  Vor einem Upload das neue Zielboard eindeutig zuordnen; COM5 war der
  bisherige Port, ist aber keine dauerhafte Geraetegarantie.
- Funktionalitaet, gespeicherte Kalibrierung und Timerdauer, sichere
  Sleep-Bestaetigung und nicht blockierenden Wetterabruf erhalten.
- Neue Version und datierte Funktionsaenderung im README gemeinsam pflegen.
  Relevante native Touchtests und ESPHome-Build ausfuehren. Softwarepruefungen
  von tatsaechlicher visueller und Touchpruefung am Board unterscheiden.

Nach der Umsetzung diese Uebergabe aktualisieren: Was ist fertig, was ist der
naechste Benutzerauftrag? Keine nicht ausgefuehrten Hardwarepruefungen behaupten.
