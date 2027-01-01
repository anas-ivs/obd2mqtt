# Handover – OBD2MQTT 0.7.24 (to local Claude Code)

## State
- Repo `anas-ivs/obd2mqtt`, branch **`claude/review-project-file-1ulru6`**, version **0.7.24**, GitHub release `0.7.24` (asset `obd2mqtt-v0.7.24-esp32s3-ota.bin`).
- Built on **0.7.11**. The source of 0.7.12–0.7.23 was never pushed and is lost. Known lost items: NimBLE error-text table, EV6 RSSI changes. Anything else the device did in 0.7.23 must be redone.
- Three cars: car1 IONIQ 5, car2 EV6, car3 **KGC** (Kia Grand Carnival YP 2019 2.2 CRDi diesel – an **MPV**, never call it a van). Car 3 is off by default.

## What 0.7.24 added
| Area | Files |
|---|---|
| `NCARS = 3`, car 3 defaults (KGC, `obd2mqtt/car3`, profile `kgc`) | `src/config.h`, `src/config.cpp` |
| Placeholder profile `kgc` (012F fuel %, 01A6 odometer, 0101 MIL + DTC count; init `ATSP0`) – **untested** | `src/default_profiles.h` |
| PID scan job `JOB_PIDSCAN`: `pidScanReport()`, `std01()`, `decodeDtcs()`, `allMessages()` | `src/poller.cpp`, `src/poller.h` |
| `POST /api/job {type:"pidscan",car:N}`; report via `GET /api/diag` (`?dl=1&scan=1` = download) | `src/web.cpp` |
| HA sensor "PID scan" (state = time + summary; attributes = JSON from `<car base>/pid_scan/attributes`), `MqttHa::publishLarge()` (streamed, bigger than the 1536-byte buffer) | `src/mqtt_ha.cpp`, `src/mqtt_ha.h` |
| UI: System → PID scan card; car lists/validation for 3 cars | `src/web_ui.h` |
| Manual, changelog | `src/help_ui.h`, `changelog.json` → `python3 tools/gen_changelog.py` |

PID scan sequence: ATZ/ATE0/ATL0/ATS0/ATH0/ATAT1/ATSTFF/ATSP0/ATI/ATRV → 7DF 0100 (protocol search) → ATDPN/ATDP → bitmaps 0120…01C0 (ORed over all ECUs) → every supported 01 PID → 0902 VIN → 7E0/7E1 × 03/07/0A → 19 Hyundai/Kia extended requests (7C6 22B002/B001/B003; 7E0 2101–2103, 2105, 2106, 2127, 22ED03, 22E001, 22E004, 1A80; 7E1 2101, 2102, 22E001; 7A0 22B008, 22C00B; 7D1 22C101). Extended answers are raw bytes only – decode after the scan.

## Local setup
```bash
git clone https://github.com/anas-ivs/obd2mqtt && cd obd2mqtt
git checkout claude/review-project-file-1ulru6
pip install platformio            # or the VS Code PlatformIO extension
pio run -e esp32s3                # → firmware/obd2mqtt-v<ver>-esp32s3-ota.bin and -factory.bin
```
- USB flash + serial log: `pio run -e esp32s3 -t upload && pio device monitor -b 115200`
- OTA over WiFi: web UI → System → Firmware update, or
  `curl -u admin:<webpass> -F "f=@firmware/obd2mqtt-v<ver>-esp32s3-ota.bin" http://<bridge-ip>/api/update` (omit `-u` if no web password)
- Only build/ship **esp32s3**, only the **ota.bin**.

## Live debugging against the bridge (same LAN)
- `GET /api/status` – firmware, heap, per-car state/values/errors
- `GET /api/log` (full) / `/api/logtail`
- `POST /api/debug?min=120` – diagnostic log (every request + raw answer)
- `POST /api/job` `{type:"raw",car:2,cmd:"ATRV"}` then poll `GET /api/job` – terminal command on car 3 (index 2)
- `POST /api/job` `{type:"test",car:2,header:"7E0",cmd:"2103",formula:"B3"}` – test a PID/formula
- `POST /api/job` `{type:"pidscan",car:2}` → poll `GET /api/job` → `GET /api/diag`
- MQTT: `obd2mqtt/car3/#` (e.g. `mosquitto_sub -h <broker> -t 'obd2mqtt/car3/#' -v`)

## Next steps
1. Enable car 3 (Settings → Cars), pick its dongle, ignition on, run System → PID scan.
2. From the scan: build the real KGC profile – fuel (012F or 7C6 22B002), odometer (01A6, 7E0 2103 or 22ED03), 12 V, MIL/DTC count. Confirm byte offsets from the raw bytes, never guess.
3. Firmware: DTC list as an MQTT/HA sensor during normal polling (decoder `decodeDtcs()` already exists).
4. HA: KGC trip log (left/arrived, km, fuel used) + fault-code notification – propose first.
5. Redo the lost 0.7.12–0.7.23 fixes the user still needs.

## Release steps
1. Bump `-DFW_VERSION` in `platformio.ini` (every build; ask before jumping versions).
2. Add an entry to `changelog.json`, run `python3 tools/gen_changelog.py`.
3. `pio run -e esp32s3`, commit, push, tag `X.Y.Z` (no `v`), GitHub release (not draft/prerelease) with `obd2mqtt-vX.Y.Z-esp32s3-ota.bin` – the online update reads `releases/latest` and picks `*-esp32s3-ota.bin`.
4. HA entity `update.obd2mqtt_bridge_firmware_2` → Install.

## Working rules (user)
- Short, concise answers. Plan first and get approval before changing code/config. Never assume – verify or ask.
- Commit only when told. Bump the version every build.
- Keep personal details private; never send them to external services.

---

# Full project history and context

## 1. Project
- ESP32 firmware: BLE ELM327 dongle in each car → ESP32-S3 in the garage (WiFi, USB power) → MQTT → Home Assistant (auto-discovery). Web UI on the bridge (`http://192.168.1.192/`).
- Fork of OBD2MQTT by Frank Fuerniss (EIBHomeControl, v0.1–0.3.23); this fork (v0.4+) by anas-ivs.
- Cars:
  | Slot | Car | Dongle | Profile | Topic |
  |---|---|---|---|---|
  | car1 | Hyundai IONIQ 5 (2023, E-GMP) – HA name "Ioniq 5 Max" | vLinker MC-IOS, found by name | `ioniq5` | `obd2mqtt/car1` |
  | car2 | Kia EV6 (2022, E-GMP) – HA name "Kia EV6 GT-Line" | OBDLink CX, MAC 48:23:35:04:67:17 | `ev6` | `obd2mqtt/car2` |
  | car3 | Kia Grand Carnival YP 2019 2.2 CRDi (MPV) "KGC" | not set yet | `kgc` (placeholder) | `obd2mqtt/car3` |
- User's goals, in priority: **never drain or wake the 12 V needlessly (absolute safeguard)**; reliable data when a car arrives home; charging-aware polling; a clear UI that fits a Galaxy Fold.

## 2. Git / release history
- Branches: `main` (merged PR #1 = up to 0.7.9), `claude/obd2mqtt` (0.7.10–0.7.11), `claude/review-project-file-1ulru6` (0.7.24, current). Only GitHub release: `0.7.9` (plus 0.7.24 if the user created it).
- Commits: v0.3.x (original author) → v0.4.0 English-only, IONIQ-only → v0.5.0 two cars → v0.6.0 find dongle by name → v0.6.2 Last data sensor → v0.6.3–0.7.1 Check now, new web UI, ESP32-S3, status LED → v0.7.2–0.7.9 poll intervals, next-poll display, Poll now never wakes a sleeping car → v0.7.10–0.7.11 look for unreachable dongle every 15 min, reset stale charging values → v0.7.24.
- Per-version details: `changelog.json` / `CHANGELOG.en.md`.
- ESP32-S3 first USB flash: factory.bin at offset 0x0.

## 3. Lost firmware 0.7.12–0.7.23 (flashed on the device until 0.7.24, source never pushed)
The device ran these; 0.7.24 (built on 0.7.11) removed them. Redo what is still wanted:
- **Car state machine**: away / arrived / charging / awake / asleep, shown as state cards in the UI.
- **SleepGate** (`src/sleep_gate.h`, AWAKE_V 13.5 V, WINDOW 4 h): at most 1 gated query per 4 h while asleep, time persisted in retained MQTT `<car>/sleep_query`; unit test `test/test_sleep_gate.cpp` (24 h simulation, 16 cases).
- **NO DATA latch**: treated as asleep until 12 V ≥ 13.5 V.
- **12 V cut-off** (`min_voltage`) overrides everything except Force poll.
- **Arrival poll**: dongle away ≥ `arrival_away_min` (2) → real arrival with 12 V above threshold is exempt from the gate (arrivalMiss limit); low 12 V goes through the gate. (0.7.16's 13.5 V rule missed a 13.1 V arrival → 0.7.17 away-duration rule.)
- **Listen for returning cars**: low-duty active BLE scan (`listen_duty` 5 %), match by name and MAC/last address, ignore 00:00:00:00:00:00 addresses (OBDLink CX showed a zero address). 0.7.15 switched passive → active scan (passive missed names).
- **Force poll** button (HA `wake_poll`, topic `wake/set`) – manual only, wakes the car; Poll now never wakes.
- Settings: `away_retry_min` 3, `arrival_away_min` 2, `listen_duty` 5, `backoff_sec` 1800.
- **ATZ rejected after wake** → ATI probe + ATZ retry in ensureReady.
- **NimBLE error text** table (return-code text is compiled out): 13, 0x205, 0x206, 0x208, 0x213, 0x216, 0x23E (fixed “[, 574]” empty errors).
- **Module temps**: 16 `bat_mod_t1..t16` PIDs (s8 of 220101 B19–B23, 220105 B12–B18, B42–B45) with `charging_only` flag (polled only while charging, no extra CAN traffic) – both E-GMP profiles had 36 PIDs.
- Web UI: settings redesign (cut-off card, FSM state cards, Bluetooth card, Time card), state dots, "⚡ charging only" marker, red marker for 00:00 addresses in the scan.
- Open then: `bat_temp_avg` missing from profiles; EV6 RSSI −95 dBm (HA history showed it started before 0.7.23 was flashed – not a firmware fault; 0.7.22 A/B rollback offered); 3D-printed case (MakerWorld) request unresolved (needs board/antenna details).

## 4. Home Assistant work (instance reached via the "HA_Custom_MCP" connector; 4366 and Oakville-Kebun are other instances – do not use them for this)
Entity prefixes: OBD2MQTT = `*_autoobd_*` (e.g. `sensor.ev6_autoobd_soc`, `button.ev6_autoobd_check_now`, `button.ioniq5_autoobd_check_now`); Torque/MyKS3 EV via Node-RED = `sensor.ev6_*` (e.g. `sensor.ev6_battery_soc`, `sensor.ev6_obd_last_seen`, `binary_sensor.ev6_obd_live`). Firmware update entity: `update.obd2mqtt_bridge_firmware_2`.

**Charging-car detection**
- `automation.ev_charging_identify_car` (new): on `sensor.charger_status_connector` → Charging. Car already known → store in `input_text.ev_charge_session_car`, stop. Else wait 15 s, then up to 2× press Poll now on both cars, wait ≤ 60 s for a known car.
- `automation.ev_charging_live_progress_notification`: first notification waits ≤ 60 s for the car (only first 3 min of a session); uses `ev6_live_soc` / `ev6_live_odometer`.
- `sensor.ev_charging_car` (template helper): Ioniq from autoobd charging (fresh < 600 s, power); EV6 from `binary_sensor.ev6_live_charging` + `ev6_live_charging_power`; "only one dongle connected" fallback removed (it caused EV6 → "Ioniq 5"); while charging with nothing detected → session car or Unknown. `sensor.ev_charging_soc`, `sensor.ev_charging_time_left` use live EV6 sensors.

**EV6 source switching (Torque vs OBD2MQTT)** – the user is back on Torque / MyKS3 EV; OBD2MQTT EV6 data stopped on 27 Dec.
- `sensor.ev6_data_source` = Torque if `sensor.ev6_obd_last_seen` ≥ `sensor.ev6_autoobd_last_data`, else OBD2MQTT.
- `sensor.ev6_live_*`: soc, soh, odometer (monotonic via `this.state`, `total_increasing`), 12v_battery, hv_voltage, battery_temp_max/min, tyre_pressure_front_left/front_right/rear_left/rear_right, charging_power (= max(−battery_power, 0) from Torque), last_data, range (OBD2MQTT range scaled by live SoC). `binary_sensor.ev6_live_charging` (fresh < 10 min and the active source says charging).
- Value pattern: `{% set tv = states('<torque>') %}{% set ov = states('<obd>') %}{% set a, b = (tv, ov) if is_state('sensor.ev6_data_source','Torque') else (ov, tv) %}{{ a if is_number(a) else (b if is_number(b) else none) }}`
- Helpers switched to live: `sensor.ev6_km_today`, `sensor.ev6_diagnostic_issue` (tyres; 12 V-low/error still autoobd), `sensor.ev6_charge_kwh_needed`, `binary_sensor.ev6_charge_needed`, `sensor.ev6_arrival_summary`.
- `automation.ev6_nightly_learn_daily_km` → live odometer. `automation.ev6_arrival_check` → extra trigger id `torque`: GPS within 150 m of home for 1 min, only if Torque live (`ev6_obd_live` itself turns on at trip start, so it is not used as a trigger).
- Data fixes: `input_text.ev_charge_session_car` = Kia EV6 GT-Line; `input_number.ev6_odo_day_start` = 60897.

**Dashboard `lovelace-car`**
- View "EV6 GT-Line" (`ev6-gt-line`): cards on live sensors, source shown, odometer chart on `sensor.ev6_live_odometer` (history from 31 Dec only). Tyre temps / diagnostics / dongle card still autoobd.
- View "EV6 Torque" (`ev6-info`, was "EV6 Info"): chips, cell-voltage graphic, power/current chart, RPM gauges, 30-day km and kWh bars, charging chart, 12 V tabs (`custom:simple-tabs`), map, collapsed raw data (`custom:expander-card`, config written from memory – verify). Not visually checked. `sensor.ev6_yearly_travelled_distance` (64,592) > odometer (60,955) – Torque value, unexplained.

## 5. KGC research (OBDb Kia-Carnival signalset, raw.githubusercontent.com/OBDb/Kia-Carnival/main/signalsets/v3/default.json)
| Request | Signal | Decode (OBDb bix/len) | OBDb year filter |
|---|---|---|---|
| 7C6 22B002 | CARNIVAL_FLI_VOL fuel litres | bix 32, len 8, ÷2 | excludes 2019 → unconfirmed |
| 7C6 22B002 | CARNIVAL_ODO_KM | bix 48, len 24 | excludes 2019 |
| 7E0 2103 | CARNIVAL_ODO (+ DPF distance since regen) | bix 456, len 32, ÷1000 km | to 2017 / from 2019 → includes 2019 |
| 7E0 22ED03 | CARNIVAL_ODO_7E0 | bix 392, len 32, ÷1000 | to 2015 / from 2017 |
| 7E0 2106 / 2127 | battery voltage | – | – |
| 7E0 22E001 / E004 | 12 V SOC/SOH | – | excludes 2019–2020 |
- OBDb bit offsets vs our `B` indices (B0 = first response byte incl. service) must be checked against the scan's raw bytes before use.
- Standard 012F fuel support is unknown. DTCs via 03/07/0A are standard. No GPS over OBD: "where" must come from a phone (HA companion app) or Torque GPS.
- Other sources: Pelican (Kia Sedona PIDs), RealDash forum (012F), Car Scanner changelog (Carnival/Sedona YP 2.2 CRDi 2018–2020 profile), OVMS #278, PieVo/eniro_elm327_wifi, WiCAN Pro profiles.
- WiCAN byte conversion: ours = wican − 2 − floor(wican / 8) (single frames: ours = wican − 1; see `src/default_profiles.h` header).

## 6. Lessons / gotchas
- **Push every build.** Cloud containers are replaced; 0.7.12–0.7.23 were lost because they were only local.
- Cloud sessions cannot create GitHub releases – create them on github.com or from the local session (`gh release create 0.7.24 firmware/obd2mqtt-v0.7.24-esp32s3-ota.bin`).
- The cloud build needed PlatformIO hosts allowed (environment "obd2mqtt"); not an issue locally.
- The HA connector sometimes drops with 502; retry after reconnecting.
- HA MCP best-practice key rotates hourly – read `ha_get_skill_guide` before config writes.
- Past mistakes to avoid: claiming something wasn't flashed without checking (the user was right), version jumps without asking (0.8.0), blaming/defending firmware without checking HA history first.
