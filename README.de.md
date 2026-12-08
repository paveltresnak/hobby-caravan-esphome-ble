# 🚐 Hobby Wohnwagen → Home Assistant (ESP32-C3 / ESPHome / BLE)

Eine Brücke zwischen dem Wohnwagen **Hobby De Luxe 495 UL** (Bedienpanel *HobbyConnect /
HobbyConnect*) und **Home Assistant**: Ein günstiger **ESP32-C3** verbindet sich
über **Bluetooth LE** mit der Steuereinheit des Wohnwagens und stellt deren Daten und
Bedienung als native HA-Entitäten bereit — Licht, Dimmer, Kühlschrank, Heizung, Boiler,
Batterie und Temperaturen.

Es ist eine **Home-Assistant-Integration über WLAN und Bluetooth LE mittels ESP32**:

```
Wohnwagen (HobbyConnect-Panel)  ──BLE──►  ESP32-C3  ──WLAN──►  Home Assistant
```

![Das „Karavan"-Dashboard in Home Assistant](docs/img/dashboard.png)

Dasselbe HobbyConnect-Modul verwenden auch **Fendt**-Wohnwagen, daher baut dieses Projekt
auf der ESPHome-Komponente [`fendt_caravan`](https://github.com/esphome/esphome/pull/13327)
(PR #13327 von *rawsludge*) auf, die wir auf volle Parität mit der HobbyConnect-App
**erweitert** und um **Steuerbefehle (WRITE)** ergänzt haben.

> ℹ️ Dieser PR wurde im August 2026 **geschlossen** (der Autor schreibt die Komponente in
> kleineren Teilen neu). Dieser Fork liegt hier und läuft eigenständig weiter — inklusive
> der Fixes für die Abstürze, die das ESPHome-Review gefunden hat (siehe
> [`docs/component-changes.md`](docs/component-changes.md)).

> 🌍 Sprachen: [Česky](README.md) · [English](README.en.md) · **Deutsch** (diese Datei)

---

## ✨ Funktionen

| Bereich | HA-Entitäten | Status |
|---------|--------------|--------|
| 🌡️ Temperaturen | innen, außen (°C) | ✅ lesen |
| 🔋 Batterie | Spannung, Strom, Ladung %, Restzeit, Temp. | ✅ lesen (`IBS0_*`) |
| 💡 Schaltbare Lichter | Küche, Bad, außen, Ambiente 1–3 — und **jeder weitere Schlüssel** des Panels ³ | ✅ Steuerung + Status |
| 🎚️ Dimmer | Wohnraum, Ambiente Heckfenster, Bett rechts/links (0–15) | ✅ Steuerung |
| 🔆 Zentral | Hauptschalter, alle Lichter | ✅ Steuerung + Status |
| 🔥 Heizung | Boiler (Fußbodenheizung je nach Modell) | ✅ Steuerung + Status |
| 🧊 Kühlschrank | Ein/Aus · Quelle (Auto/Gas/12V/230V) · Temperatur (1–5) | ✅ Steuerung + Status |
| 🔌 Stromversorgung | 230 V verbunden, Firmware-Version | ✅ lesen |
| 💧 Frischwassertank | Füllstand in % (0 / 25 / 50 / 75 / 100) | ✅ lesen ¹ |
| 📶 Verbindung zum Wohnwagen | BLE verbunden / außer Reichweite | ✅ lesen ² |
| 🩺 ESP-Diagnose | Uptime, WLAN-Signal, Firmware-Version, Neustart, BLE trennen (frei für die offizielle App) | ✅ |
| ❄️ Klima Dometic FreshJet (nur manche Modelle, z. B. 540 KMFE) | an/aus, Modus, Lüfter, Solltemperatur | ✅ Bedienung + Zustand (ab 1.5.0) |
| 🔎 Panel-Verkehr | jeder Befehl und jede Panel-Meldung im Verlauf der Entität — Befehle vom Handy testen, ohne Log | ✅ Diagnose |

> ¹ Die Skala von `WATER_LEVEL` ist **grob in 25-%-Schritten** (beim Befüllen verifiziert,
> 01.07.2026), keine Liter. Das Panel misst **nur on demand** — einen frischen Wert sendet es,
> wenn am Panel die Wasseranzeige geöffnet wird; das ESP fordert daher alle 10 min alle
> Variablen neu an (`net-BT_VARS`).
> ² Der echte BLE-Verbindungsstatus (`binary_sensor`), **nicht** `Stromversorgung` — das ist
> das 230-V-Netz. Außer Reichweite werden die Messwerte *Unavailable* statt veralteter Werte.
> ³ Was im einen Wohnwagen ein unbelegter Ausgang ist, ist im anderen ein echtes Licht
> (`LIGHT_WASCH` = WC-Licht im Hobby 460 UFE und laut Nutzerbericht das Badlicht im Hobby
> Ontour 2025 – dann `type: wasch` statt `dusche`), und andere Modelle melden sogar
> Schlüssel, die der 495 UL gar nicht kennt (`LIGHT_DECKE`, `LIGHT_THERME` im 540 KMFE). Es genügt
> `key_name: <SCHLÜSSEL>` unter `switch:` — kein C++-Eingriff nötig. Liste:
> [`docs/protocol-keys-full.md`](docs/protocol-keys-full.md).

## ⚡ Was du brauchst

- 🏠 **Home Assistant** — eine laufende Instanz
- 🧩 **ESPHome** — am einfachsten als HA-Add-on
- 📡 **ESP32-C3** (mit BLE; ⚠️ nur 2,4-GHz-WLAN) + USB-C-Kabel und Stromversorgung
- 📶 **2,4-GHz-WLAN** in Reichweite des Wohnwagens

👉 **Schritt für Schritt von Null:** [`docs/getting-started.de.md`](docs/getting-started.de.md)

## 🧰 Hardware

- **ESP32-C3** (SuperMini) — Achtung: **nur 2,4-GHz-WLAN** (5 GHz verbindet nicht).
- Wohnwagen **Hobby De Luxe 495 UL** mit *HobbyConnect*.
- BLE-Gerät `HobbyConnect Data`, MAC `XX:XX:XX:XX:XX:XX` (eigene per Scan ermitteln).
- Details: [`docs/hardware.md`](docs/hardware.md).

## 🚀 Schnellinstallation

1. ESPHome (hier als Docker-Container auf einem Synology NAS, Dashboard auf Port 6052).
2. `esphome/secrets.example.yaml` → `secrets.yaml` kopieren und WLAN eintragen
   (**`secrets.yaml` nicht committen**).
3. Erstes Flashen über [web.esphome.io](https://web.esphome.io) (*Prepare for first use*, USB),
   danach OTA: `esphome run esphome/hobby-caravan.yaml`.
4. Die erweiterte Komponente liegt lokal unter `esphome/my_components/fendt_caravan/`.
5. Schritt für Schritt: [`docs/flashing.md`](docs/flashing.md).

## 📡 BLE-Protokoll

Die vollständige Schlüsselzuordnung (`TEMP_IN`, `LIGHT_*`, `FRIDGE_*`, `IBS0_*` …) und die
**Steuerbefehl-Formate** (`cmd-tgl:KEY` für Ein/Aus, `net-KEY-N` zum Dimmen) sind in
[`docs/ble-protocol.md`](docs/ble-protocol.md) dokumentiert — per Reverse Engineering an
einem realen Gerät ermittelt. Ein vollständiger Katalog: [`docs/protocol-keys-full.md`](docs/protocol-keys-full.md).

## 🏠 Home Assistant

Ein Beispiel-Dashboard (der Reiter „Karavan") liegt in [`ha/`](ha/), beschrieben in
[`docs/home-assistant.md`](docs/home-assistant.md).

## 🙏 Danksagung

Dieses Projekt baut auf der Arbeit anderer auf — Dank an:
- **[@rawsludge](https://github.com/esphome/esphome/pull/13327)** (Ahmet) — ursprüngliche ESPHome-
  Komponente `fendt_caravan` (PR #13327) und Reverse Engineering des Fendt/HobbyConnect-Protokolls.
- **tomjeppis** — Protokollierung der Heizungs-/Truma-Variablen (`HEATER_*`, `AC_TRUMA_*`) via nRF Connect.
- **[BastyJuice](https://github.com/BastyJuice/Hobby_Caravan_Serial_2_CI-BUS_Connectivity)** — dieselben Variablen direkt vom CI-Bus per RS232 (LSG), inkl. Befehle für die Dometic-Klima.
- Der HA-Community-Thread *„Hobby Connect for Hobby Caravans"* (#889146) und seine Mitwirkenden.

## 📄 Lizenz

- **Unsere eigenen Inhalte** (Dokumentation, Dashboard, Konfiguration) — **MIT** (siehe `LICENSE`).
- Die **Komponente `fendt_caravan`** ist von ESPHome abgeleitet und behält dessen **Dual-Lizenz**
  (C++ `GPLv3`, Python `MIT`) — siehe
  [`esphome/my_components/fendt_caravan/NOTICE.md`](esphome/my_components/fendt_caravan/NOTICE.md).
