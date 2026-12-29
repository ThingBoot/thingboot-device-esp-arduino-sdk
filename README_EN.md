<p align="right">
  English | <a href="./README.md">中文</a>
</p>

<h1 align="center">ThingBoot Device SDK</h1>
<p align="center"><b>Enterprise-grade free SDK for developers — works out of the box, zero learning curve</b></p>

---

> **License & Billing Notice**
>
> - This SDK is **free** for developers, distributed as precompiled closed-source libraries (`.a` + headers), with no per-developer or per-build limits.
> - Each developer account gets **100 free device connections per year** — enough to cover a dev team's annual prototyping volume. Devices simply register on the ThingBoot Console.
> - Managing and controlling devices via the Open Platform API is metered and billed (mainly used by end customers; developers typically don't need it).
> - Fees apply only when a product enters **mass production**: the factory pays the platform access fee, plus optional Open Platform API usage fees.
> - With this policy, we hope to encourage developers to build and retrofit hardware products on the ThingBoot standard.
> - Unauthorized redistribution, reverse engineering, decompilation, or development of competing products/platforms based on this SDK is prohibited.

---

## Features

- **Full-Stack Network Access**: Built-in WiFi, Ethernet and 4G Cat.1, with optional BLE master/slave networking.
- **Cloud-Ready**: Out-of-the-box MQTT/HTTPS connection to the ThingBoot platform with auto-reconnect and OTA upgrades.
- **Local Network Service**: Pure LAN mode with HTTP/TCP endpoints for offline local control.
- **Hardware Minimalism**: Developers only write peripheral drivers (LED, relay, sensor, etc.); platform-side thing models close the feature loop.
- **Precompiled & Closed-Source**: Distributed as `.a` static libraries + headers. Source code is not available.

## Capability Overview

### Connectivity & Provisioning

- **WiFi**: multi-candidate connection (5 candidates + hidden APs), automatic reconnect, zombie-AP (connected but no Internet) detection and failover
- **AP provisioning**: configuration mode (no device ID / no bench + boot connection failure / forced config mode) automatically opens a `TBC-<deviceID>` hotspot + HTTP config API — connect a phone and go; never opens again once a bench is saved, and runtime network loss never reopens it
- **Engineering APs**: built-in safe / debug / config recognition plus developer-defined production-test APs with exact SSID matching

### Network Modes

- **WiFi**: built into the base library, works out of the box (ESP8266 / all ESP32 variants)
- **Ethernet / GSM**: on-demand addons (W5500 SPI Ethernet, ML307 4G Cat.1)
- **BLE master/slave networking**: optional addon with gateway support, discovery & binding (find/bind), and neighbor forwarding without WiFi channel coupling

### Platform Connection

- **Registration & activation**: reg/v4 signing protocol, activation-code verification, workbench assignment
- **MQTT**: 8 downlink topic subscriptions, last will, QoS1, automatic reconnect, uplink/downlink packing and dispatch
- **Thing model**: full Order / Event / State / Config pipelines
- **OTA**: three-stage flow (signed download → magic pre-check & flash → reboot → report at registration) with automatic retries
- **NTP**: dual-channel sync (via registration + MQTT), timezone management
- **Message limits**: payload up to 1024B (complete JSON), topic up to 128B, 1157B MQTT buffer; `publishMessage` returns an error enum, `reportEvent/reportState/replyMessage` remain `bool`, and failures are reported through `onDebug`

### Local & Private Deployment

- **LAN services**: HTTP/TCP interfaces in LAN-only mode — **local control even without Internet**
- **Private deployment**: private broker (MQTT credentials / topics / registration path override), private gateway (HTTP sync responses / heartbeat)

### Gateway (addon)

- **Child table**: child ID / product type ID / active-time maintenance with persistence and automatic online detection (configurable timeout)
- **Message forwarding**: platform orders routed to children through the product's own transport (RF / RS485 / Zigbee, ...); child messages uplinked via the gateway
- **Platform consistency**: change events (add/remove/online/offline), reconcile-on-connect, platform management primitives — all built in, zero code

### Developer Experience

- **Addon model**: base library always linked + addons on demand (ether / gsm / ble / bridge / gateway) — `install()` and go
- **Debug logs**: always compiled in; register `device.onDebug()` to receive category-tagged logs, no build flags
- **Peripheral framework**: button debounce / long-press system menu (5 s provisioning, 7 s safe mode), three-state LED machine
- **Config system**: declarative config items (defaults / range checks / readable & writable via provisioning and platform)
- **Tooling**: JSON compatibility layer (cJSON-based, Arduino_JSON-compatible usage), timers, full error-code set, boot logs that decode cleanly


## Supported Platforms

| Platform | MCU | Status |
|----------|-----|--------|
| ESP8266 | ESP8266EX | ✅ |
| ESP32 | ESP32-WROOM / WROVER | ✅ |
| ESP32-S2 | ESP32-S2 | ✅ |
| ESP32-S3 | ESP32-S3-WROOM | ✅ |
| ESP32-C3 | ESP32-C3 | ✅ |
| ESP32-C6 | ESP32-C6 | ✅ |
| ESP32-C2 / C61 | - | ❌ Requires ESP-IDF component mode |

## Build Environment

### ESP8266
- Framework: [Arduino-ESP8266](https://github.com/esp8266/Arduino)
- PlatformIO Platform: `espressif8266`
- Framework Version: `3.30102.0` (Arduino-ESP8266 3.1.2)

### ESP32
- Framework: [Arduino-ESP32](https://github.com/espressif/arduino-esp32)
- PlatformIO Platform: `espressif32`
- Framework Version: `3.3.2`

> ESP32-C2 and ESP32-C61 require ESP-IDF component mode and are not supported by the Arduino SDK.

## Quick Start

### Option 1: PlatformIO (Recommended)

#### 1. Add Dependency

In your project's `platformio.ini`:

```ini
[env:esp8266]
platform = espressif8266
board = esp12e
framework = arduino

lib_deps = https://github.com/ThingBoot/thingboot-device-esp-arduino-sdk.git
```

WiFi connectivity works out of the box (the base library is linked automatically). For Ethernet / GSM see "Connectivity Addons" below. Debug logs need no switch — register a `device.onDebug` callback to receive them.

#### 2. Include Header

```cpp
#include <Arduino.h>
#include "ThingBootSDK.h"
```

#### 3. Write Your Application

```cpp
ThingBootDevice device;

void setup() {
    Serial.begin(115200);

    // Set product information (obtain from the ThingBoot console)
    device.setProduct("your-product-key", "your-product-secret",
                      "your-board", "your-mcu", "your-firmware-version");

    // Register platform command callback
    device.Order.onOrder([](const char* mid, JSONVar data) {
        Serial.print("Received order: ");
        Serial.println(JSON.stringify(data));
        device.Order.replyMessage(mid, "{\"result\":\"ok\"}");
    });

    // Initialize SDK (connect network, log in to platform, etc.)
    device.setup();
}

void loop() {
    device.loop();  // Maintain SDK main loop, heartbeat, reconnection, etc.
}
```

### Runtime Modes and Restart

`setMode()` records the requested system mode. The application decides whether and when to restart; the SDK never restarts automatically:

- **Before `device.setup()`**: the requested mode is applied during this initialization; no restart is needed.
- **After `device.setup()` starts**: the request applies only on the next boot. It does not change the active mode or reconfigure AP, BLE, network, or private-deployment subsystems.
- If several requests are made before being applied, the last one wins.
- `getMode()` returns the currently active mode. After a post-setup request, it continues to return the previous mode until restart.

```cpp
// Before setup(): enter config during this initialization
device.setMode("config");
device.setup();
```

```cpp
// While running: the active mode remains unchanged; platform applies on the next boot
device.setMode("platform");

// After replies and data persistence, the application chooses when to restart
device.restart();
```

### Option 2: Arduino IDE

1. Download `dist.zip` for the desired version from the [Releases page](https://github.com/ThingBoot/thingboot-device-esp-arduino-sdk/releases).
2. Extract to get `include/`, `lib/`, `examples/`, etc.
3. In Arduino IDE select **Sketch → Include Library → Add .ZIP Library...**, or manually copy the folder to `Documents/Arduino/libraries/ThingBootSDK/`.
4. Select the `.a` library for your target board:
   - ESP8266: `lib/libthingboot_device_esp8266.a`
   - ESP32: `lib/libthingboot_device_esp32.a`
5. Rename the selected `.a` file to `libThingBootSDK.a` and place it in the library's `src/` folder.
6. Create `library.properties` in the library folder:

```properties
name=ThingBootSDK
version=1.3.0
author=ThingBoot
maintainer=support@thingboot.com
sentence=ThingBoot Device SDK
paragraph=Precompiled closed-source SDK for connecting ESP devices to ThingBoot IoT platform.
category=Communication
url=https://github.com/ThingBoot/thingboot-device-esp-arduino-sdk
architectures=esp8266,esp32
precompiled=true
```

7. Open **File → Examples → ThingBootSDK → BasicUsage**, compile and upload.

> Arduino IDE is recommended only for quick evaluation. Feature switches (Ethernet/GSM/Debug) are best managed through `platformio.ini`.

## Directory Structure

```plain
lib/thingboot-device-esp-arduino-sdk/
├── include/
│   └── ThingBootSDK.h            # Public API header
│   └── ThingBootSDK/             # Public headers grouped by module
├── lib/
│   ├── libthingboot_device_esp8266.a            # Base libraries (per chip, linked automatically)
│   ├── libthingboot_device_esp32.a
│   ├── libthingboot_addon_net_ether_esp8266.a   # Addon library (Ethernet, on demand)
│   ├── libthingboot_addon_net_gsm_esp8266.a     # Addon library (GSM, on demand)
│   ├── libthingboot_addon_bridge_esp8266.a      # UART/SPI Bridge addon (on demand)
│   └── ...                       # Base + addons for the other chips
├── examples/
│   └── BasicUsage/
│       ├── BasicUsage.ino
│       └── platformio.ini
├── library.json
├── extra_script.py
├── README.md
├── README_EN.md
└── LICENSE.md
```

## Engineering and Production-Test APs

Call `device.Network.ignoreEngineering(true)` before setup to ignore SDK-built-in official engineering APs while preserving brand-specific and explicitly registered production-test APs. Register up to five production-test APs before `device.setup()`; matching uses the exact full SSID, and registering the same SSID again updates its password and function code:

```cpp
device.Network.addTestAP("FACTORY-A01", "12345678", "A01");
// After entering production-test mode: device.Network.getTestCode()
```

## Connectivity Addons

Connectivity and Mesh extensions use an addon model: the base library includes WiFi and platform capabilities; Ethernet / GSM / BLE ship as separate addon libraries, enabled on demand. Two steps:

1. Add the switch to `build_flags` in `platformio.ini` — `extra_script.py` will link the matching addon library:
   - `-DTBD_ETHER` → `libthingboot_addon_net_ether_<chip>.a` (Ethernet, W5500)
   - `-DTBD_GSM` → `libthingboot_addon_net_gsm_<chip>.a` (4G Cat.1 ML307)
   - `-DTBD_BLE` → `libthingboot_addon_net_ble_<chip>.a` (BLE master/slave links and neighbor forwarding)
   - `-DTBD_BRIDGE` → `libthingboot_addon_bridge_<chip>.a` (UART/SPI byte bridging)
2. Call the install function in your code before `device.setup()` to register the driver (member-style calls are equivalent wrappers of the free functions `tb_addon_net_*_install()`).

W5500 Ethernet takes a complete SPI configuration. Set SCK/MISO/MOSI to `-1` for framework defaults, or RST to `-1` when no hard-reset pin is used:

```cpp
TbEthernetConfig ethernet;
ethernet.driver = TB_ETHERNET_DRIVER_W5500;
ethernet.spi.sck = 12;
ethernet.spi.miso = 13;
ethernet.spi.mosi = 11;
ethernet.spi.cs = 10;
ethernet.spi.rst = 14;
// The Arduino W5500 addon currently uses the default SPI host and polling; keep irq at -1.
device.Network.installEthernet(ethernet);
```

GSM installation configures the module, UART, APN and power control together. Initialize the UART before install. `uart.baud = 0` enables automatic baud detection, while `enable_pin = -1` disables power control:

```cpp
Serial1.begin(115200);
TbGsmConfig gsm;
gsm.driver = TB_GSM_DRIVER_ML307;
gsm.uart.serial = &Serial1;
gsm.uart.baud = 115200;
gsm.apn = "cmnet";
gsm.enable_pin = 5;
gsm.enable_active_low = true;
device.Network.installGSM(gsm);
```

BLE requires no hardware configuration:

```cpp
device.Network.installBLE();       // BLE master/slave networking
```

Invalid configuration returns `ERR_NETWORK_CONFIG_INVALID` (20007), and an unknown chip returns `ERR_NETWORK_CHIP_UNKNOWN` (20001). Calling related `Network` APIs without an installed driver returns `ERR_NETWORK_DRIVER_MISSING` (20002). Multiple addons can be enabled together. BLE is available on ESP32, ESP32-S3, ESP32-C3 and ESP32-C6, not on ESP8266 or ESP32-S2.

## BLE Local Configuration (addon)

With `-DTBD_BLE` and `device.Network.installBLE()`, Mesh uses the Mesh network layer, native SAR and reliable unicast, while BLE provisioning retains its independent GATT channel. A normal unbound IP device passively scans for a standard iBeacon for 4 seconds before WiFi initialization, using UUID `04D4BCBB-B3FA-4B94-BAD0-D2166CF564F1`; the first match enters configuration mode for that boot without authentication, acknowledgement or storage writes, and a miss stops BLE. Safe, explicit-config, WiFi-verify and test modes skip this scan. Bound children and BLE gateways continue Mesh startup; ESP32, S3, C3 and C6 can run WiFi/MQTT alongside BLE in the master role, with TTL=0 for master/slave unicast. Long-pressing the system button no longer clears gateway/master bindings; unbinding and rebinding use authenticated platform or configuration paths.

With the BLE addon installed, configuration mode exposes only BLE GATT; otherwise it falls back to the AP provisioning hotspot. Configuration mode is entered only by an explicit request, the boot-entry beacon, or WiFi-only boot failure with no workbench configured. A zero device ID alone is not an entry condition, and runtime disconnection does not switch modes. `child_scan` opens both network admission and discovery, reporting config candidates asynchronously through `child_found`. The `mesh` action implements prepare/secure/commit/abort GATT provisioning: P-256/ECDH and AES-CCM protect NetKey/AppKey, while the child generates DevKey locally. The gateway uses `0x0001`, children receive increasing addresses from `0x0002`, and re-admission after deletion allocates a new address. Config candidates must be provisioned; only existing nodes use `TOPIC_BIND`. Configuration advertising uses `TBC-<deviceID>` (or `TBC-<last 3 MAC bytes>` without an ID) and the configuration service UUID.

### GATT Service

| Purpose | UUID |
|---|---|
| Configuration service | `00004643-0000-1000-8000-00805f9b34fb` |
| Device information (read) | `00004649-0000-1000-8000-00805f9b34fb` |
| Command (write) | `00004d43-0000-1000-8000-00805f9b34fb` |
| Request body (write) | `00005444-0000-1000-8000-00805f9b34fb` |
| Status and responses (notify) | `00005453-0000-1000-8000-00805f9b34fb` |

The device prefers MTU 512. Clients must still fragment according to the negotiated ATT MTU-3 and must not assume large writes are available.

### Request Flow

1. Read the information characteristic to obtain the protocol version, MAC, activation state and configuration state.
2. Subscribe to the status characteristic.
3. Write a complete UTF-8 JSON command header to the command characteristic:

```json
{"v":1,"mid":"a1b2c3d4","method":"POST","action":"wifi","len":38}
```

4. Write the request body as a raw JSON byte stream to the data characteristic, fragmented by MTU. `len` is the complete body length. A GET request uses `len=0` and does not write the data characteristic.
5. Read the response stream from notifications. The stream is one JSON header line, `\n`, then `len` bytes of raw response body. Example header:

```json
{"v":1,"mid":"a1b2c3d4","code":200,"msg":"ok","len":2}
```

Asynchronous status events use the same stream format, with `event/status/state` in the header and a status JSON body.

### Actions

BLE and AP HTTP provisioning share the same local configuration logic:

- `info`: device, MAC, WiFi, IP, workbench and configuration state
- `wifi`: GET current network; POST saves or deletes a credential in `slot=0~4` without connecting immediately
- `mesh`: POST prepare/secure/commit/abort for Mesh GATT provisioning
- `complete`: save the workbench and reboot to verify the five WiFi slots
- `network` / `mode` / `device`: read/write product config mappings
- Empty action: GET `id/key/secret/bench/gateway/network/timezone` (same behavior as the AP hotspot); POST master/gateway/bench/timezone
- `ether`: query or connect Ethernet
- `restart`: delayed restart

A non-zero `master/gateway` cannot be assigned before activation; the public APIs return `ERR_SYSTEM_DEVICE_NOT_ACTIVATED` (10012). The configuration channel has nothing to do with access codes: an access code is a developer R&D quota credential that can only be set at firmware build time via `setActiveCode()` — no external write path exists. Production devices activate automatically via the reg flow (MAC lookup) once online; clients simply observe `status` events (`idle`/`activating`/`activated`) for the result.

> `TBD_DEBUG` is deprecated: since v1.3 debug logs are always compiled in; register a `device.onDebug` callback to receive them — no build flag needed.

## Configuration Synchronization

- `saveConfig/resetConfig/clearConfig` only persist values locally and never invoke `onConfig`; `onConfig` fires only after a successful cloud-initiated write via config/server, with the SDK sending the existing result under the same mid.
- `reportConfig(name, value)` generates a mid via the SDK, while `reportConfig(name, value, mid)` lets the application correlate the ACK itself. Both preserve the JSON type and publish `{name:value}`; a true return only means the publish path was accepted, with no local save or ACK wait.
- `onConfigAck` fires only for a non-empty mid with data entirely absent. It does not invoke `onConfig` or generate a second response. Explicit `data:null`, an empty mid, or a missing mid is not a valid ACK. A mid correlates one report rather than a configuration revision; the application owns in-flight uniqueness and revision handling.

## Bridge Addon

UART/SPI byte bridging uses a dedicated addon: add `-DTBD_BRIDGE` to `build_flags` and call `tb_addon_bridge_install()` before `device.setup()`, then use `device.Bridge.setupUart()` or `setupSpi()`. Bridge APIs return `ERR_NETWORK_DRIVER_MISSING` without the addon, and the base library does not compile the Bridge implementation.

## Gateway Addon

For gateway products (child device table maintenance + platform message forwarding, transport-agnostic): add `-DTBD_GATEWAY` to `build_flags` and call `device.Gateway.install(maxChildren)` before `device.setup()` to explicitly set the maximum number of child devices for the product (a wrapper of `tb_addon_gateway_install(maxChildren)`; install declares the role and allocates the table for that capacity), then register the child order callback via `device.Gateway.onChildOrder()`. See the "Gateway" chapter of the official documentation.

> **ESP8266 with 1MB flash**: the gateway addon stores the child table in LittleFS — OTA will not be possible on 1MB parts. Do not use it on products that need OTA.

## Third-Party Open-Source Software Notice

This SDK is built upon the following open-source projects (in addition to the Arduino core libraries). Their licenses are independent of this SDK's commercial terms:

| Project | Repository | License |
|---|---|---|
| ArduinoHttpClient | https://github.com/arduino-libraries/ArduinoHttpClient | Apache-2.0 |
| cJSON | https://github.com/DaveGamble/cJSON | MIT |
| PubSubClient | https://github.com/knolleary/pubsubclient | MIT |

You are responsible for ensuring that your final firmware complies with the applicable open-source license requirements. ThingBoot assumes no liability for third-party open-source license compliance.

## Licensing & Billing

- **Free SDK**: free to download, compile and develop with; no per-developer or per-build limits.
- **100 free devices per year**: each developer account can connect 100 devices per year at no charge (covers prototyping volume); register devices on the [ThingBoot Console](https://console.thingboot.com).
- **Production-stage billing**: once a product enters mass production, the factory pays the platform access fee; Open Platform API usage (optional, mainly for end customers) is metered separately.
- **Purchase & inquiries**: contact `license@thingboot.com` or purchase via the ThingBoot Console.

## Support

- Technical Support: `support@thingboot.com`
- Sales & Licensing: `license@thingboot.com`
- Documentation: [docs.thingboot.com](https://docs.thingboot.com)

---

**Copyright © 2026 ThingBoot Technology Co., Ltd. All rights reserved.**
