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
