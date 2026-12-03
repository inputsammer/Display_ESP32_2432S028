# Uebergabe fuer die Weiterentwicklung

Dieses Repository enthaelt die separate ESPHome-Firmware fuer das
ESP32-2432S028-Farbdisplay mit Touch. Diese Datei vermittelt einer neuen
KI den Arbeitsstand und die naechsten Benutzerwuensche ohne Chatverlauf.
Technik, Pins, Einrichtung, Bedienung und Hardwarebelege stehen im
[README](README.md); diese Angaben dort pflegen, nicht hier duplizieren.

## Aktueller Stand

Die Hauptfirmware ist `display.yaml`, Version **0.2.1**. Dieser Stand wurde
auf dem neuen ESP32 installiert. Die bisherige Auswahl zeigt acht beschriftete
Felder. Ein Icon-Menue und eine eigene Systeminfo-Seite sind **noch nicht
implementiert**. Die Version im Quelltext und die Git-Historie sind fuer
spaetere Staende massgeblich.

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

## Naechster Benutzerwunsch

Der Benutzer findet die aktuelle Oberflaeche langweilig und bevorzugt
die Optik der urspruenglichen Stoppuhr-Testseite. Gewuenscht sind:

- Funktionsauswahl beim Start **mit Icons statt Textbeschriftungen**.
- Ein Gestaltungsvorschlag, der sich sichtbar an der schoenen Testseite
  orientiert, statt einfach die vorhandenen Textkacheln weiterzufuehren.
- Eine eigene **Systeminfo-Seite**, insbesondere mit Firmware-Version
  und CPU-Last sowie passenden weiteren Diagnosewerten.

Diese Anforderungen beschreiben den naechsten Arbeitsumfang, keine bereits
fertige Umsetzung. Ein konkreter visueller Entwurf wurde noch nicht ausgewaehlt.
Zunaechst einen kurzen, konkreten Vorschlag vorstellen; die Frage nach einem
Vorschlag nicht als Freigabe zum sofortigen Flashen interpretieren.

## Gestaltungsvorschlag, nicht Benutzerentscheidung

Als Ausgangspunkt eignet sich ein 3-x-3-Icon-Menue fuer die bisherigen acht
Funktionen plus Systeminfo. Grosse, eindeutig erkennbare Symbole auf dunklem
Hintergrund, ein tuerkiser Rahmen und klare Farbakzente greifen den Test auf.
Geeignete Motive: Stoppuhr, Sanduhr, Thermometer, Uhr, Wetterwolke, WLAN,
Display, Schlafsymbol und Info/Chip. Im Auswahlmenue keine Textlabels;
Funktionsseiten duerfen weiterhin Titel, grosse Werte und Bedienhinweise haben.

Icons muessen bei 320 x 240 Pixeln gut unterscheidbar und mit ausreichenden
Touchflaechen bedienbar sein. Eigene gezeichnete Symbole oder passend lizenzierte
Iconquellen verwenden; keine ungeklaerten Bildrechte oder neue externe Dienste.
Anzeigegeometrie und Touchziele gemeinsam aendern, einschliesslich Drehung.

Fuer Systeminfo sind Firmware-Version mit eingebettetem Buildsuffix,
ESPHome-Version, CPU-Takt, freier Heap, Laufzeit und Reset-Grund sinnvoll.
CPU-Takt ist **keine CPU-Last**. Nur tatsaechlich verfuegbare Messungen anzeigen:
Loop-Zeit oder freie Speichermenge nicht als erfundene Last-Prozentzahl ausgeben.
Falls eine belastbare CPU-Auslastungsmessung nicht verfuegbar ist, diese Grenze
erklaeren und eine korrekt benannte Diagnosealternative vorschlagen.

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
