#pragma once
#include <Arduino.h>

// User manual – stored in flash, served at /help
static const char HELP_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>OBD2MQTT – Manual</title>
<style>
:root{--bg:#f4f5f7;--card:#fff;--fg:#1d2330;--mut:#6b7385;--bd:#dfe3ea;--acc:#1f6feb;--ok:#1a7f37;--err:#cf222e;--warn:#9a6700;--code:#eef1f5}
@media(prefers-color-scheme:dark){:root{--bg:#0f1218;--card:#181c24;--fg:#e6e9ef;--mut:#8b93a5;--bd:#2a303c;--acc:#4c8dff;--ok:#3fb950;--err:#f85149;--warn:#d29922;--code:#11151c}}
*{box-sizing:border-box}body{margin:0;font:16px/1.6 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;background:var(--bg);color:var(--fg)}
header{background:var(--card);border-bottom:1px solid var(--bd);padding:14px 16px;position:sticky;top:0;z-index:2}
header h1{margin:0;font-size:18px}header .sub{color:var(--mut);font-size:13px}
header a{color:var(--acc);text-decoration:none;font-size:14px;float:right;margin-top:4px}
main{max-width:860px;margin:0 auto;padding:16px}
section{background:var(--card);border:1px solid var(--bd);border-radius:12px;padding:6px 20px 14px;margin-bottom:16px}
h2{font-size:19px;margin:16px 0 8px}h3{font-size:16px;margin:16px 0 6px}
a{color:var(--acc)}code,kbd{font-family:ui-monospace,Menlo,Consolas,monospace;font-size:.88em;background:var(--code);border:1px solid var(--bd);border-radius:5px;padding:1px 5px}
table{border-collapse:collapse;width:100%;font-size:14.5px;margin:8px 0}th,td{border-bottom:1px solid var(--bd);padding:6px 6px;text-align:left;vertical-align:top}th{color:var(--mut);font-weight:500}
.toc{columns:2;column-gap:24px;padding-left:18px}@media(max-width:600px){.toc{columns:1}}
.box{border-left:4px solid var(--acc);background:var(--code);padding:8px 12px;border-radius:0 8px 8px 0;margin:10px 0}
.box.warn{border-color:var(--warn)}.box.ok{border-color:var(--ok)}
ol li,ul li{margin:3px 0}
details{border:1px solid var(--bd);border-radius:8px;padding:6px 12px;margin:8px 0}summary{cursor:pointer;font-weight:600}
#q{width:100%;margin-top:10px;font:inherit;padding:8px 11px;border:1px solid var(--bd);border-radius:8px;background:var(--bg);color:var(--fg)}
mark{background:#ffe58a;color:#000;border-radius:3px;padding:0 1px}
.chk{display:flex;gap:10px;align-items:flex-start;padding:7px 0;border-bottom:1px solid var(--bd)}.chk:last-child{border:0}
.dot{flex:none;width:10px;height:10px;border-radius:50%;margin-top:7px;background:var(--mut)}.dot.ok{background:var(--ok)}.dot.err{background:var(--err)}.dot.warn{background:var(--warn)}
.hide{display:none!important}.nores{color:var(--mut);text-align:center;padding:20px}
</style></head><body>
<header><a href="/">← back to the interface</a><h1>OBD2MQTT – Manual</h1><div class="sub" id="ver">User manual</div>
<input id="q" type="search" placeholder="Search the manual … (e.g. “NO DATA”, “update”, “password”)" oninput="search(this.value)"></header>
<main>
<p class="nores hide" id="nores">Nothing found – try another term.</p>

<section id="check">
<h2>Your system right now</h2>
<p style="margin:0 0 6px;color:var(--mut);font-size:14px">Live check of your device – with a link to the matching help.</p>
<div id="checks"><div class="chk"><span class="dot"></span><span>Loading status …</span></div></div>
</section>

<section id="contents">
<h2>Contents</h2>
<ol class="toc">
<li><a href="#about">What does the device do?</a></li>
<li><a href="#requirements">What do I need?</a></li>
<li><a href="#install">First installation</a></li>
<li><a href="#setup">Setup step by step</a></li>
<li><a href="#usage">The interface</a></li>
<li><a href="#ha">Values in Home Assistant</a></li>
<li><a href="#values">Which values are available?</a></li>
<li><a href="#custom">Adding your own values</a></li>
<li><a href="#update">Updating the firmware</a></li>
<li><a href="#backup">Backup &amp; restore</a></li>
<li><a href="#battery">12 V battery &amp; saving power</a></li>
<li><a href="#led">Status LED</a></li>
<li><a href="#troubleshooting">Troubleshooting</a></li>
<li><a href="#glossary">Glossary</a></li>
</ol>
</section>

<section id="about">
<h2>1. What does the device do?</h2>
<p>The small ESP32 in your garage connects via <b>Bluetooth</b> to the OBD2 dongle in your car, reads data such as <b>state of charge (SoC)</b>, <b>battery temperature</b> and <b>odometer</b> and sends it via <b>MQTT</b> to <b>Home Assistant</b>.</p>
<p>This is how it fits together:</p>
<div class="box">Car (OBD2 dongle) ⟶ <i>Bluetooth</i> ⟶ ESP32 in the garage ⟶ <i>WiFi</i> ⟶ MQTT broker ⟶ Home Assistant</div>
<p>As soon as the car is within range (typically 5–15 m) and awake – e.g. while charging – the values arrive automatically. If the car is away or asleep, Home Assistant keeps the last value.</p>
</section>

<section id="requirements">
<h2>2. What do I need?</h2>
<ul>
<li>An <b>ESP32</b> (e.g. ESP32-DevKitC) with a USB power supply within Bluetooth range of the car.</li>
<li>A <b>Bluetooth LE OBD2 dongle</b> (ELM327 compatible, “BLE” or “Bluetooth 4.0”), e.g. Vgate iCar Pro BLE, vLinker MC+/FS, Veepeak BLE+, OBDLink CX. <i>Classic Bluetooth dongles (without “LE”) do not work.</i></li>
<li>WiFi in the garage.</li>
<li>An <b>MQTT broker</b> (e.g. the Mosquitto add-on in Home Assistant) with user and password.</li>
<li>Home Assistant with the <b>MQTT integration</b> set up.</li>
</ul>
</section>

<section id="install">
<h2>3. First installation (once, via USB)</h2>
<ol>
<li>Connect the ESP32 to your computer with a USB cable.</li>
<li>Open <a href="https://espressif.github.io/esptool-js/" target="_blank">espressif.github.io/esptool-js</a> in <b>Chrome</b> or <b>Edge</b>.</li>
<li>Click <b>Connect</b> (baud rate 460800) and select the USB port. If it does not work: hold the <kbd>BOOT</kbd> button on the ESP32 while connecting.</li>
<li>Click <b>Erase Flash</b> (removes the old firmware).</li>
<li>Choose the file <code>obd2mqtt-vX.Y.Z-esp32-<b>factory</b>.bin</code>, address <code>0x0</code>, click <b>Program</b>.</li>
<li>After “Done”, briefly disconnect the ESP32 from power and reconnect it.</li>
</ol>
<div class="box warn">The <b>factory.bin</b> is for USB only. For later updates via the interface use the <b>ota.bin</b> (see <a href="#update">chapter 9</a>).</div>
</section>

<section id="setup">
<h2>4. Setup step by step</h2>
<h3>4.1 Connect to the device</h3>
<ol>
<li>Connect your phone or laptop to the WiFi <code>OBD2MQTT-xxxx</code> – password <code>obd2mqtt</code>.</li>
<li>Usually the setup page opens by itself, otherwise open <code>http://192.168.4.1</code> in the browser.</li>
</ol>
<h3>4.2 WiFi</h3>
<ol>
<li>Tab <b>Settings</b> → next to “SSID” click <b>Scan</b> and select your WiFi.</li>
<li>Enter the WiFi password.</li>
</ol>
<h3>4.3 MQTT</h3>
<p>Enter the broker address (IP of your Home Assistant or MQTT server), port <code>1883</code>, user and password. “Bridge base topic” (default <code>obd2mqtt</code>) is used for the bridge itself (online status, firmware update). Each car gets its own base topic and Home Assistant device under <b>Cars</b>.</p>
<h3>4.4 Pair the dongle</h3>
<ol>
<li>Park the car with the dongle plugged in nearby.</li>
<li>Under <b>Cars</b> click <b>Scan for dongles</b> (takes 6 s).</li>
<li>Click <b>Use for …</b> next to the matching entry for car 1 (and for car 2 with its own dongle) – entries marked with ★ are most likely OBD dongles. Leave the UUID fields empty, they are detected automatically. After the first connection the detected dongle (name, type, ELM version) is shown in the car's card on the Status tab. Dongles whose MAC changes on every power-up (e.g. vLinker MC+) are found by their Bluetooth name instead: picking a dongle with a random address sets <b>Find dongle by</b> to “Bluetooth name” automatically.</li>
</ol>
<p><b>Up to three cars:</b> enable car 2 or car 3 (car 3 = KGC, Kia Grand Carnival), give it a name, a Home Assistant device name, a base topic (default <code>obd2mqtt/car2</code> / <code>obd2mqtt/car3</code>), its profile and its dongle. The ESP32 connects to one car at a time and serves whichever car is due – a charging car is polled every cycle, a sleeping car only gets a short voltage check. While one car is being polled, the others wait a few seconds.</p>
<p><b>PID scan</b> (System tab): for a car without a tested profile. Pick the car, switch the ignition on (or start the engine) and press <i>Scan car</i>. It detects the protocol, lists every supported standard PID with its value, reads the VIN, check engine light and fault codes, and tries known Hyundai/Kia requests with raw bytes. The result can be copied or downloaded and is sent to Home Assistant as the car’s “PID scan” sensor.</p>
<h3>4.5 Save</h3>
<p>Click <b>Save &amp; restart</b>. The ESP32 now connects to your WiFi. Afterwards you can reach it at <code>http://obd2mqtt.local</code> or at the IP address assigned by your router (see the device list of your router).</p>
<h3>4.6 Choose the vehicle profile</h3>
<ol>
<li>Tab <b>Profile</b> → choose the matching profile (“Hyundai IONIQ 5” or “Kia EV6”) → <b>Use for …</b> the car. Each car has its own profile, so battery capacity and consumption can differ.</li>
<li>Switch the car on or let it charge, choose the car at the top right, then click <b>Test</b> next to “soc”. If a plausible value appears, everything is set up.</li>
</ol>
<div class="box ok">Done! From now on the <b>Status</b> tab shows the current values, and one device per car plus an “OBD2MQTT Bridge” device appear in Home Assistant.</div>
</section>

<section id="usage">
<h2>5. The interface</h2>
<table>
<tr><th>Tab</th><th>What for?</th></tr>
<tr><td><b>Status</b></td><td>Current values, connection status (WiFi, MQTT, Bluetooth), log. One card per car with its values, connection and last error. <b>Poll now</b> fetches new values for that car immediately (a sleeping car is not woken). Under the OBD line: when the next poll happens. Log buttons: <b>Copy</b>, <b>Download</b>, <b>Delete</b>.</td></tr>
<tr><td><b>Profile</b></td><td>Which values are polled, how often (column “Interval s”) and how they are calculated. <b>Test</b> lets you try any value immediately.</td></tr>
<tr><td><b>Terminal</b></td><td>For advanced users: send commands directly to the dongle.</td></tr>
<tr><td><b>Settings</b></td><td>WiFi, cars and dongles, polling times, status LED, MQTT, time of day, password for the interface.</td></tr>
<tr><td><b>System</b></td><td>Version, reason of the last restart, restart, factory profiles, backup &amp; restore, changelog, firmware update.</td></tr>
</table>
<h3>Important settings</h3>
<table>
<tr><th>Setting</th><th>Meaning</th><th>Default</th></tr>
<tr><td>Polling ON/OFF</td><td>Switch per car on the status page (and in Home Assistant as switch “Polling” of that car). When OFF the bridge no longer connects to the car – e.g. at the workshop or during long parking. Test, terminal and “Poll now” keep working. Survives a restart.</td><td>ON</td></tr>
<tr><td>12V minimum voltage</td><td>Below this value no polling takes place, to protect the 12 V battery.</td><td>12.2 V</td></tr>
<tr><td>Car asleep below</td><td>If the 12 V voltage is below this value, the car is off and not charging. The bridge then sends <b>no requests to the car</b> (each one would wake it up) and only measures the voltage at the dongle once a minute. As soon as the car wakes up by itself (driving, charging, preconditioning, 12 V top-up), normal polling resumes. An awake IONIQ 5 is at about 14.7 V, a sleeping one at 12.4–12.8 V. With a 12 V lithium battery (resting voltage ~13.3 V) raise the value to about 13.6 V. 0 = always poll.</td><td>13.2 V</td></tr>
<tr><td>12V warning below</td><td>If the 12 V voltage drops below this value, Home Assistant reports “12V low” (and the log a warning). Good for a notification before the battery is flat. 0 = off.</td><td>12.0 V</td></tr>
<tr><td>Check 12V while car is asleep</td><td>While the car sleeps only the 12 V is checked (does not wake the car), every N minutes. The Home Assistant button “Poll now” (or the button on the Status card) checks right away – useful in an automation when the charger starts, so polling begins without waiting.</td><td>30</td></tr>
<tr><td>Poll while car is asleep</td><td>Poll once every N minutes even while asleep (briefly wakes the car). 0 = never. “Poll now” does not wake a sleeping car (12 V check only).</td><td>0</td></tr>
<tr><td>Poll interval while charging</td><td>Interval for all values while the car charges (AC or DC, PIDs “charging” / “charging_dc” = 1). PIDs with a longer profile interval (odometer, SOH) keep theirs. 0 = profile intervals.</td><td>60 s</td></tr>
<tr><td>Poll interval when awake</td><td>Interval while the car is awake and not charging. 0 = profile intervals.</td><td>300 s</td></tr>
<tr><td>Awake, not charging: polls, then slower</td><td>After this many polls at the awake interval (car awake but not charging), the bridge switches to the slower interval below. Charging, waking up and Poll now start the count again.</td><td>3</td></tr>
<tr><td>… then poll every</td><td>Slow interval when awake and not charging. 0 = never slower.</td><td>1800 s</td></tr>
<tr><td>Reset charging values after no data for</td><td>If a car delivers no data for this long (driven off while charging, dongle unreachable, or nothing since a restart), charging, DC charging, charging power and HV current are set to 0 once – otherwise Home Assistant would keep showing “charging” from the retained MQTT value. A charging car is polled every minute, so this never hits a real charge. SoC, odometer etc. keep their last value. 0 = off.</td><td>30 min</td></tr>
<tr><td>Dongle not reachable – look every</td><td>If the dongle cannot be reached (car away, or the dongle sleeps with the car), the bridge looks for it this often. That sends nothing to the car, so it cannot wake it. When the dongle is back, everything is polled at once – unless the car is asleep, then only the 12 V is checked. “Poll now” connects immediately.</td><td>15 min</td></tr>
<tr><td>Pause when car does not respond</td><td>Waiting time if the car is asleep.</td><td>600 s</td></tr>
<tr><td>Keep BLE connected permanently</td><td>“no” = dongle may sleep between polls (recommended).</td><td>no</td></tr>
<tr><td>IP address</td><td>“automatic (DHCP)” or a static address. “Use current values” fills in IP, mask, gateway and DNS of the running connection. The address must be outside the router's DHCP range. If the static IP does not work after the restart (no WiFi or MQTT broker not reachable), the bridge automatically uses DHCP and reports this in the log and under System.</td><td>DHCP</td></tr>
<tr><td>Web password</td><td>Protects the interface. Log in with user <code>admin</code>.</td><td>empty</td></tr>
<tr><td>Time zone</td><td>For the time in the log. Choose from the list; the current time on the device is shown below.</td><td>Malaysia (MYT-8)</td></tr>
<tr><td>Store log permanently</td><td>Log survives restarts – helpful for troubleshooting.</td><td>yes</td></tr>
</table>
</section>

<section id="ha">
<h2>6. Values in Home Assistant</h2>
<p>The values appear <b>automatically</b> – you do not need to configure anything in Home Assistant. Under <i>Settings → Devices &amp; services → MQTT</i> you will find a device with the configured name and, among others, these sensors:</p>
<table>
<tr><th>Sensor</th><th>Meaning</th></tr>
<tr><td>SoC</td><td>State of charge of the traction battery in %</td></tr>
<tr><td>Battery temp max / min</td><td>Highest/lowest temperature in the battery</td></tr>
<tr><td>Odometer</td><td>Total km</td></tr>
<tr><td>12V battery</td><td>Voltage of the 12 V battery</td></tr>
<tr><td>OBD dongle connected</td><td>“Connected” if the car was reachable last time</td></tr>
<tr><td>Vehicle profile</td><td>Name of the active profile (details as attributes)</td></tr>
<tr><td>BLE signal / Last error</td><td>Diagnostics</td></tr>
</table>
<p>You can use the SoC e.g. in <b>evcc</b> as vehicle SoC or for automations (“notify me at 80 %”).</p>
<p>For your own evaluations the device additionally sends all values including the profile as one JSON to <code>obd2mqtt/state</code> after each poll, e.g. <code>{"profile":"Hyundai IONIQ 5 / Kia EV6","values":{"soc":71.5,…}}</code>.</p>
</section>

<section id="values">
<h2>7. Which values are available?</h2>
<p>In the <b>Profile</b> tab you can enable or disable individual values with the checkbox in column “Active” – the checkbox in the column header switches all at once – and then click <b>Save profile</b>. In the factory profiles all values are active.</p>
<h3>Hyundai IONIQ 5 (also Kia EV6, IONIQ 6)</h3>
<p>All values are active: SoC, battery temperature max/min, odometer, SoH (battery health), raw BMS SoC, calculated range, HV voltage/current, charging power, charging / DC charging, and tyre pressure/temperature for all four tyres.</p>
<h3>Range</h3>
<p>The range shown in the cockpit cannot be read. “Range (calculated)” estimates it from SoC × battery capacity ÷ consumption. Adapt the formula to your car, e.g. <code>B34/2/100*63/0.17</code> for 63 kWh and 17 kWh/100 km.</p>
<h3>How often is polled?</h3>
<p>Set under Settings → Polling, the same for both cars:</p>
<table>
<tr><th>Car state</th><th>Interval</th></tr>
<tr><td>Charging (AC or DC – value “Charging” or “DC charging” = 1)</td><td>every 60 s</td></tr>
<tr><td>Awake, not charging</td><td>3 polls every 5 min, then every 30 min</td></tr>
<tr><td>Asleep (12 V below “Car asleep below”)</td><td>no queries – only the 12 V is checked every 30 min</td></tr>
<tr><td>Dongle not reachable (car away or dongle asleep)</td><td>look for the dongle every 15 min; when found: all values polled at once (a sleeping car is still not woken); after a failed setup with the dongle in range: 2 quick retries after 60 s</td></tr>
<tr><td>Awake by 12 V but no answer (NO DATA, e.g. 12 V top-up)</td><td>next attempt after 30 min (“Pause when car does not respond”)</td></tr>
</table>
<p>Values with a longer interval in the profile (odometer, SOH) keep their own. The car card shows when the next poll happens; Home Assistant has the sensor “Next poll”. <b>Poll now</b> polls right away – a sleeping car is not woken, only its 12 V is checked.</p>
</section>

<section id="custom">
<h2>8. Adding your own values (for the curious)</h2>
<ol>
<li>Profile → <b>+ PID</b>.</li>
<li>Enter <b>Header</b> (control unit, e.g. <code>7E4</code>) and <b>Command</b> (e.g. <code>220101</code>) – you can find such information in forums or projects such as evDash, WiCAN or OVMS.</li>
<li>First enter <code>B3</code> as formula and press <b>Test</b>. You will see all received bytes with their number (B0, B1, …).</li>
<li>Adjust the formula until the value is correct. Helpers: <code>u16(B3,B4)</code> = 2-byte number, <code>s8(B5)</code> = signed number, <code>bit(B6,2)</code> = single bit, <code>lt(a,b)</code>/<code>gt(a,b)</code> = comparison (1/0), <code>min</code>/<code>max</code>, <code>CAP</code>/<code>CONS</code> = battery capacity/consumption. Use the last value of another value by its ID, e.g. <code>-(u16(B3,B4)*0.5-1600)*hv_voltage/1000</code> = charging power from current and voltage.</li>
<li>Set unit, class and interval, tick “Active” and click <b>Save profile</b>. Home Assistant creates the sensor automatically.</li>
</ol>
<p>Tip: use <b>Save copy…</b> beforehand to back up your profile – just enter a name, e.g. “My IONIQ 5”. You change the display name of a profile in the <b>Name</b> field.</p>
</section>

<section id="update">
<h2>9. Updating the firmware</h2>
<ol>
<li>Tab <b>System</b> → under “Firmware update” choose the file <code>obd2mqtt-vX.Y.Z-esp32-<b>ota</b>.bin</code>.</li>
<li>Click <b>Upload</b>. The bar shows the progress, afterwards the ESP32 restarts and the page shows the new version.</li>
</ol>
<p>Settings and profiles are kept. What has changed is listed in the <b>Changelog</b> in the System tab. New factory profiles are applied with <b>Restore factory profiles</b> (overwrites your own changes to <code>ioniq5</code>).</p>
</section>

<section id="backup">
<h2>9a. Backup &amp; restore</h2>
<p>In the <b>System</b> tab → “Backup &amp; restore”:</p>
<ul>
<li><b>Download backup</b> saves all settings and vehicle profiles as file <code>obd2mqtt-backup-DATE.json</code>.</li>
<li>Checkbox <b>incl. passwords</b>: only tick it if you store the file securely – it then contains the WiFi, MQTT and web password in plain text.</li>
<li><b>Restore</b>: choose the file, select whether <b>Settings</b> and/or <b>Profiles</b> should be applied, confirm. The device restarts afterwards.</li>
<li>With a backup without passwords, the currently stored passwords are kept.</li>
</ul>
<div class="box">Tip: before re-flashing with “Erase Flash”, always take a backup including passwords – afterwards the device is set up again within a minute (connect to the setup WiFi → System → Restore).</div>
</section>

<section id="battery">
<h2>10. 12 V battery &amp; saving power</h2>
<ul>
<li>The dongle stays plugged into the car and needs a little power. Use a dongle with <b>automatic sleep mode</b>.</li>
<li>The firmware disconnects Bluetooth between polls so that the dongle can sleep.</li>
<li>If the car does not respond (it is asleep), polling pauses for 10 minutes.</li>
<li>If the 12 V voltage drops below the minimum voltage, polling is paused.</li>
<li>If you do not drive for a longer time (holiday): unplug the dongle.</li>
</ul>
</section>

<section id="led">
<h2>10a. Status LED</h2>
<p>ESP32-S3 and ESP32-C3 boards have an RGB LED that shows what the bridge is doing. With more than one car it shows the car currently being served; the most important state wins (e.g. a firmware update over everything else).</p>
<table>
<tr><th>LED</th><th>Meaning</th></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#3b82f6;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Blue, slow blink</td><td>Connecting to the dongle (searching / pairing)</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#22c55e;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Green, flash per reply</td><td>Polling – each flash is one reply from the car</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#15803d;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Dim green</td><td>Idle between polls (or connected, waiting)</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#1e40af;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Short blue pulse every 5 s</td><td>Car asleep – only the 12 V is checked</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#eab308;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Yellow</td><td>Dongle not found / no data from an awake car</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#f97316;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Orange</td><td>WiFi OK, MQTT broker not connected</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#e5e7eb;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>White, slow blink</td><td>No WiFi connection</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#a855f7;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Purple, slow blink</td><td>Setup hotspot active (no WiFi configured / reachable)</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#06b6d4;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Cyan, fast blink</td><td>Firmware update running</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#ef4444;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Red, fast blink</td><td>Safe mode after repeated crashes</td></tr>
<tr><td><span style="display:inline-block;width:11px;height:11px;border-radius:50%;background:#00000000;border:1px solid #8888;vertical-align:-1px;margin-right:6px"></span>Off</td><td>Brightness 0, no LED GPIO set, or a board without RGB LED (classic ESP32)</td></tr>
</table>
<p><b>Settings → Status LED:</b> GPIO of the LED (default 48 on the ESP32-S3, 8 on the C3) and brightness (0 = off). Not sure which GPIO? Enter a number and press <b>Test</b> – that GPIO lights red, green, blue for 3 s, no saving needed. Most S3 boards use 48, some 38.</p>
</section>

<section id="troubleshooting">
<h2>11. Troubleshooting</h2>
<div class="box"><b>Diagnostic report for beta testers</b><br>
If no values or wrong values arrive, a diagnostic report helps most:
<ol>
<li>Car within Bluetooth range, ideally switched on or charging.</li>
<li>Status page → <b>Diagnostics</b> section → <b>Create diagnostic report</b> (takes up to about 1 minute, the car is woken up for it).</li>
<li><b>Copy</b> or <b>Download</b> and post it e.g. in the forum.</li>
</ol>
The report contains firmware, dongle, profile, every init response (a <code>?</code> means “rejected by the dongle”), every query with raw response and bytes, and the calculated values – but no WiFi names, IP addresses or passwords. Please still have a quick look before publishing it.<br>
For problems that only occur occasionally: switch on the <b>diagnostic log</b> – for 2 hours every request with its raw response is written to the log.</div>
<details><summary>“NO DATA” or “CAN ERROR”</summary>
<p>The car is asleep. The control units only respond when the car is switched on or charging. This is normal – Home Assistant keeps the last value. For testing: switch the car on or plug in the charging cable.</p></details>
<details><summary>“Dongle not reachable”</summary>
<p>Car not within range, dongle asleep or the Bluetooth connection is too weak. “BLE signal” should be better than about −85 dBm – otherwise move the ESP32 closer to the car. Important: the dongle must not be connected to a phone app at the same time.</p></details>
<details><summary>Dongle with PIN (e.g. WiCAN Pro)</summary>
<p>Some dongles can only be used after pairing. For the <b>WiCAN Pro</b>: enable Bluetooth in its interface and select the protocol “elm327”. Then enter the PIN here under Settings → Cars (default <code>123456</code>) and save. The bridge pairs automatically on the first connection; the log shows “BLE pairing OK”. On “pairing failed” check the PIN – the old pairing is discarded and rebuilt on the next attempt.</p></details>
<details><summary>No values arrive in Home Assistant</summary>
<p>Check in the Status tab whether “MQTT” is green. If not: check broker address, user and password. The MQTT integration must be set up in Home Assistant.</p></details>
<details><summary>“Incomplete response” in the log</summary>
<p>The dongle did not deliver a long response completely. The firmware then retries automatically. If it happens often: add <code>ATST96</code> to the init commands in the profile.</p></details>
<details><summary>A value is obviously wrong</summary>
<p>Click <b>Test</b> next to the value in the profile and compare with the display in the car. Often just the byte number in the formula is wrong (see <a href="#custom">chapter 8</a>).</p></details>
<details><summary>Interface not reachable</summary>
<p>Briefly disconnect the ESP32 from power. If the WiFi is not reachable for 3 minutes, it opens the setup WiFi <code>OBD2MQTT-xxxx</code> again. If the firmware hangs for longer than 60 s, it restarts by itself.</p></details>
<details><summary>Red notice “Safe mode”</summary>
<p>The firmware crashed several times in a row and therefore runs without Bluetooth. Check recently changed settings or the profile and then click <b>Restart normally</b>. The stored log shows what happened before.</p></details>
<details><summary>I forgot the web password</summary>
<p>Reinstall via USB with <b>Erase Flash</b> (<a href="#install">chapter 3</a>). Afterwards all settings are deleted – with a <a href="#backup">backup</a> (without passwords) everything else is back quickly.</p></details>
<details><summary>Asking for help</summary>
<p>In the Status tab click <b>Copy</b> at the log and pass on the text together with the version (top left).</p></details>
</section>

<section id="glossary">
<h2>12. Glossary</h2>
<table>
<tr><td><b>OBD2</b></td><td>Diagnostic connector in the car, usually in the footwell on the driver's side.</td></tr>
<tr><td><b>Dongle / ELM327</b></td><td>The small adapter in the OBD2 connector that provides the data via Bluetooth.</td></tr>
<tr><td><b>BLE</b></td><td>Bluetooth Low Energy – power-saving Bluetooth.</td></tr>
<tr><td><b>SoC / SoH</b></td><td>State of Charge / State of Health of the battery.</td></tr>
<tr><td><b>PID</b></td><td>A value that can be queried, or the command for it.</td></tr>
<tr><td><b>Header</b></td><td>Address of the control unit in the car that is queried (e.g. 7E4 = battery management on the IONIQ 5).</td></tr>
<tr><td><b>MQTT</b></td><td>Messaging protocol through which Home Assistant receives the values.</td></tr>
<tr><td><b>OTA</b></td><td>“Over the air” – firmware update via WiFi.</td></tr>
<tr><td><b>RSSI</b></td><td>Signal strength in dBm. −60 is very good, −90 very weak.</td></tr>
</table>
</section>
</main>

<script>
const $=id=>document.getElementById(id);
const esc=s=>String(s??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
// ---------- Live-Prüfung ----------
function chk(state,text,link){return `<div class="chk"><span class="dot ${state}"></span><span>${text}${link?` – <a href="#${link}" onclick="openSec('${link}')">Help</a>`:''}</span></div>`}
function openSec(id){search('');$('q').value='';const d=document.querySelector('#'+id+' details');if(d)d.open=true}
async function check(){try{const s=await (await fetch('/api/status')).json();
 $('ver').textContent='User manual · firmware v'+s.fw;
 let h='';
 h+=s.safe_mode?chk('err','<b>Safe mode active</b> – Bluetooth is off.','troubleshooting'):'';
 h+=s.wifi.connected?chk('ok',`WiFi connected to <b>${esc(s.wifi.ssid)}</b> (${s.wifi.rssi} dBm)`):chk('err','No WiFi – check the setup.','setup');
 h+=s.mqtt?chk('ok','MQTT connected – values go to Home Assistant.'):chk('err','MQTT not connected – no values in Home Assistant.','troubleshooting');
 const cars=(s.cars||[]).filter(c=>c.enabled);
 if(!cars.length)h+=chk('warn','No car enabled yet (Settings → Cars).','setup');
 for(const c of cars){const b=c.ble,n='<b>'+esc(c.name)+'</b>: ';
  if(!b.mac)h+=chk('warn',n+'no dongle set up yet.','setup');
  else if(b.connected)h+=chk('ok',n+`dongle connected${b.rssi?' ('+b.rssi+' dBm)':''}`);
  else h+=chk(b.last_ok_s>=0?'ok':'warn',n+`dongle ${esc(b.mac)} currently not connected${b.last_ok_s>=0?' – last reachable '+fmt(b.last_ok_s)+' ago (normal: Bluetooth is disconnected between polls, one car at a time)':' – never reached'}.`,b.last_ok_s>=0?'':'troubleshooting');
  const act=(c.pids||[]).filter(p=>p.enabled),got=act.filter(p=>p.age_s>=0);
  h+=got.length?chk('ok',n+`profile <b>${esc(c.profile_name||c.profile)}</b>: ${got.length} of ${act.length} values received (e.g. ${esc(got[0].name)} = ${esc(got[0].value)} ${esc(got[0].unit)}).`)
              :chk('warn',n+`profile <b>${esc(c.profile_name||c.profile)}</b>: no values yet – switch the car on or let it charge.`,'values');
  if(c.voltage!==undefined)h+=chk(c.voltage<12.2?'warn':'ok',n+`12 V battery ${c.voltage.toFixed(1)} V`,c.voltage<12.2?'battery':'');
  if(c.last_error)h+=chk('warn',n+'last message <code>'+esc(c.last_error)+'</code>','troubleshooting')}
 h+=chk('ok','Last restart: '+esc(s.reset_reason||'–')+' · uptime '+fmt(s.uptime));
 $('checks').innerHTML=h}catch(e){$('checks').innerHTML=chk('err','Status not available.')}}
const fmt=s=>s<60?s+' s':s<3600?Math.round(s/60)+' min':s<86400?Math.round(s/3600)+' h':Math.round(s/86400)+' days';
check();setInterval(check,10000);
// ---------- Search ----------
const secs=[...document.querySelectorAll('main section')].filter(x=>x.id!=='check'&&x.id!=='contents');
secs.forEach(x=>x.dataset.html=x.innerHTML);
function search(q){q=q.trim();let any=false;
 secs.forEach(x=>{x.innerHTML=x.dataset.html;
  if(!q){x.classList.remove('hide');return}
  const hit=x.textContent.toLowerCase().includes(q.toLowerCase());x.classList.toggle('hide',!hit);
  if(hit){any=true;x.querySelectorAll('details').forEach(d=>{if(d.textContent.toLowerCase().includes(q.toLowerCase()))d.open=true});mark(x,q)}});
 ['check','contents'].forEach(id=>$(id).classList.toggle('hide',!!q));
 $('nores').classList.toggle('hide',!q||any)}
function mark(root,q){const w=document.createTreeWalker(root,NodeFilter.SHOW_TEXT);const nodes=[];while(w.nextNode())nodes.push(w.currentNode);
 const re=new RegExp(q.replace(/[.*+?^${}()|[\]\\]/g,'\\$&'),'gi');
 nodes.forEach(n=>{if(!re.test(n.nodeValue))return;re.lastIndex=0;const s=document.createElement('span');s.innerHTML=esc(n.nodeValue).replace(new RegExp(esc(q).replace(/[.*+?^${}()|[\]\\]/g,'\\$&'),'gi'),m=>'<mark>'+m+'</mark>');n.replaceWith(s)})}
</script>
</body></html>)HTML";
