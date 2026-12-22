# How-to: ESPHome-Konfiguration in Home Assistant per SSH aktualisieren

Stand: 21.12.2026. Gilt fuer den HA-Server `192.168.1.81` (Home Assistant Supervised auf Armbian).
**Keine Passwoerter in diese Datei schreiben.**

## 1. Wichtige Pfade

| Was | Pfad auf dem Server |
|---|---|
| ESPHome-Konfigurationen | `/usr/share/hassio/homeassistant/esphome/` |
| Aktive Datei fuer das Display | `.../esphome/test.yaml` |
| Secrets | `.../esphome/secrets.yaml` |
| ESPHome-Add-on (Docker) | Container `app_5c53de3b_esphome` |

Im Studio Code Server heisst derselbe Ordner `config/esphome`. Der SSH-Zugang auf Port 22 landet auf dem **Host**, nicht im Add-on. Deshalb stimmen `/config` und `/homeassistant` dort nicht.

## 2. Verbinden

```powershell
ssh root@192.168.1.81
```

Das Passwort wird abgefragt. Besser: SSH-Schluessel einrichten (`ssh-keygen`, dann `ssh-copy-id` bzw. den oeffentlichen Schluessel in `~/.ssh/authorized_keys` eintragen). Dann braucht man kein Passwort mehr.

## 3. Konfiguration aktualisieren

1. **Sichern** (Version im Namen):
   ```powershell
   ssh root@192.168.1.81 "cp /usr/share/hassio/homeassistant/esphome/test.yaml /usr/share/hassio/homeassistant/esphome/test.yaml.bak-0.4.0"
   ```
2. **Hochladen** (vom Arbeitsordner aus):
   ```powershell
   cd C:\Projekt\Display_ESP32_2432S028_work
   scp display.yaml root@192.168.1.81:/usr/share/hassio/homeassistant/esphome/test.yaml
   ```
3. **Windows-Zeilenenden entfernen** (nur falls noetig):
   ```powershell
   ssh root@192.168.1.81 "sed -i 's/\r$//' /usr/share/hassio/homeassistant/esphome/test.yaml"
   ```
4. **Komponenten frisch laden:** In `test.yaml` bei `external_components` den Wert `refresh: 0s` setzen (Standard `1d`):
   ```powershell
   ssh root@192.168.1.81 "sed -i 's/refresh: 1d/refresh: 0s/' /usr/share/hassio/homeassistant/esphome/test.yaml"
   ```
5. **Pruefen** (validiert im ESPHome-Add-on):
   ```powershell
   ssh root@192.168.1.81 "docker exec -w /config/esphome app_5c53de3b_esphome esphome config test.yaml"
   ```
   Erfolgreich, wenn am Ende die ausgeschriebene Konfiguration kommt und kein `ERROR` steht.
6. **Installieren:** In HA unter ESPHome Builder `test.yaml` oeffnen und *Installieren > Drahtlos*. Alternativ per SSH:
   ```powershell
   ssh root@192.168.1.81 "docker exec -w /config/esphome app_5c53de3b_esphome esphome run test.yaml --device OTA --no-logs"
   ```

## 4. Secrets pruefen und ergaenzen

Nur die **Namen** anzeigen, nie die Werte:
```powershell
ssh root@192.168.1.81 "cut -d: -f1 /usr/share/hassio/homeassistant/esphome/secrets.yaml"
```
Benoetigt werden: `wifi_ssid`, `wifi_password`, `api_key`, `ap_password`, `display_ap_ssid`, `ota_password`, `web_username`, `web_password`. Fehlt einer, meldet die Pruefung `Secret '...' not defined`. Dann im Studio Code Server in `secrets.yaml` ergaenzen.

## 5. Typische Fehler

| Meldung | Ursache und Loesung |
|---|---|
| `Could not find directory '.../components'` | `external_components` zeigt auf `type: local`. Auf `type: git` mit `url: https://github.com/inputsammer/Display_ESP32_2432S028` umstellen. |
| `Could not clone ... private` | Repository ist privat. Es muss oeffentlich sein, sonst kann HA nicht laden. |
| `Secret 'xyz' not defined` | Eintrag in HA-`secrets.yaml` ergaenzen (Abschnitt 4). |
| Geraet hat wieder alte Version | In HA wurde mit einer aelteren `test.yaml` installiert. Datei neu hochladen und installieren. |
| `esphome: command not found` | Befehl lief auf dem Host. Ueber `docker exec ... app_5c53de3b_esphome` ausfuehren. |

## 6. Aenderungen erst pushen

HA laedt die Komponenten (`display_ui`, `display_weather`, `xpt2046`) aus GitHub, Branch `main`. Aenderungen unter `components\` muessen **vorher committet und gepusht** sein, sonst baut HA mit dem alten Stand.

## 7. Sicherheit

- SSH-Passwort nicht weitergeben, nicht in Dateien oder Chats ablegen. Wurde es genannt, aendern.
- Besser mit SSH-Schluessel statt Passwort arbeiten und Passwort-Login abschalten.
- Nach dem Hochladen die `refresh`-Einstellung wieder auf `1d` setzen.
