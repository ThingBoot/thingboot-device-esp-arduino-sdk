<p align="right">
  <a href="./README_EN.md">English</a> | 中文
</p>

<h1 align="center">芯步设备 SDK</h1>
<p align="center">ThingBoot Device SDK</p>
<p align="center"><b>面向开发者的企业级免费 SDK —— 开箱即用，零学习成本</b></p>

---

> **授权与计费说明**
>
> - 本 SDK **免费**向开发者开放，以预编译闭源库（`.a` + 头文件）形式分发，不限开发人数、不限编译次数。
> - 每个开发者帐号每年享有 **100 台设备免费接入额度**——几乎覆盖一个开发者团队全年产品开发涉及的样机量；设备在芯步控制台注册即可接入。
> - 通过开放平台调用 API 管理和控制设备按量收费（该部分主要面向终端客户，开发者通常无需使用）。
> - 仅在产品进入**量产阶段**时，才向工厂收取平台接入费，以及开放平台接口调用费（可选）。
> - 我们希望通过这个措施，鼓励开发者使用芯步标准来开发和改造硬件产品。
> - 未经授权，禁止以任何形式再分发、逆向工程、反编译本 SDK，或基于本 SDK 开发同类产品/平台。

---

## 特性

- **全栈网络接入**：内置 WiFi、以太网、4G Cat.1，并支持按需启用 BLE 主从组网
- **平台直连**：开箱即用的 MQTT/HTTPS 平台连接，支持自动重连与 OTA 升级
- **局域网服务**：纯局域网模式下开放 HTTP/TCP 接口，支持无网本地控制
- **硬件极简**：开发者仅需编写 LED、继电器、传感器等硬件驱动，平台端定义物模型即可完成功能闭环
- **预编译闭源**：以 `.a` 静态库 + 头文件分发，源码不开放

## 功能概览

### 接入与配网

- **WiFi 联网**：多候选连接（5 个候选 + 隐藏热点）、断线自动重连、僵尸热点（能连但无外网）识别与换网
- **AP 配网**：配置模式（无设备 ID / 无 bench 且开机联网失败 / 强制配置模式）自动开放 `TBC-<设备ID>` 热点 + HTTP 配置接口，手机直连即配；保存 bench 后永不开放，运行中断网不再开启
- **工程 AP**：safe / debug / config 内置识别，开发者可注册自定义产测 AP——产线测试与开发调试零模板接入

### 网络形态

- **WiFi**：base 库内置，开箱即用（ESP8266 / ESP32 全系）
- **以太网 / GSM**：addon 按需启用（W5500 SPI 以太网、ML307 4G Cat.1）
- **BLE 主从组网**：addon 按需启用，支持主从 / 网关、发现绑定（find/bind）、邻接消息转发，无需 WiFi 信道对齐

### 平台连接

- **注册与激活**：reg/v4 签名协议、激活码校验、工作台归属
- **MQTT**：8 个下行主题订阅、遗嘱消息、QoS1、断线自动重连、上下行报文组包与分发
- **物模型**：命令（Order）/ 事件（Event）/ 状态（State）/ 配置（Config）全链路
- **OTA 升级**：三段式流程（签名下载 → 魔数预检烧写 → 重启 → 注册时上报结果），失败自动重试
- **NTP 对时**：注册顺带 + MQTT 请求双通路，时区管理
- **消息边界**：Payload 最大 1024B（含完整 JSON）、Topic 最大 128B，MQTT 缓冲区 1157B；`publishMessage` 返回错误枚举，`reportEvent/reportState/replyMessage` 保持 `bool`，失败原因通过 `onDebug` 输出

### 本地与私有化

- **局域网服务**：纯局域网模式开放 HTTP/TCP 接口，**无网也可本地控制**
- **私有化部署**：私有 broker（MQTT 参数 / 主题 / 注册路径替换）、私有网关（HTTP 同步应答 / 心跳）

### 网关（addon）

- **子设备表**：ID / 产品类型 ID / 活动时间维护，持久化存储，在线状态自动判定（可配时限）
- **消息转发**：平台命令按子设备查表转发到产品传输层（RF / RS485 / Zigbee 等自定），子设备消息经网关上行
- **平台一致性**：变更即上报（增删 / 上下线事件）、上线即对账、平台增删查管理原语，SDK 内置零实现

### 开发体验

- **addon 模型**：base 库必链 + addon 按需追加（ether / gsm / ble / bridge / gateway），`install()` 即启用
- **调试日志**：全库恒带，`device.onDebug()` 注册即输出，按模块分类过滤，无需编译开关
- **外设框架**：按钮消抖 / 长按系统菜单（5s 配网 / 7s 安全模式）、LED 三态状态机
- **配置体系**：Config 声明式配置项（默认值 / 范围校验 / 配网与平台可读写）
- **工具链**：JSON 兼容层（cJSON 实现，Arduino_JSON 用法兼容）、Timer 定时器、全量错误码、异常解码友好的启动日志


## 支持平台

| 平台 | 芯片 | 状态 |
|------|------|------|
| ESP8266 | ESP8266EX | ✅ |
| ESP32 | ESP32-WROOM / WROVER | ✅ |
| ESP32-S2 | ESP32-S2 | ✅ |
| ESP32-S3 | ESP32-S3-WROOM | ✅ |
| ESP32-C3 | ESP32-C3 | ✅ |
| ESP32-C6 | ESP32-C6 | ✅ |
| ESP32-C2 / C61 | - | ❌ 需 ESP-IDF 组件方式 |

## 构建环境

### ESP8266
- 框架：[Arduino-ESP8266](https://github.com/esp8266/Arduino)
- PlatformIO 平台：`espressif8266`
- Framework 版本：`3.30102.0`（Arduino-ESP8266 3.1.2）

### ESP32
- 框架：[Arduino-ESP32](https://github.com/espressif/arduino-esp32)
- PlatformIO 平台：`espressif32`
- Framework 版本：`3.3.2`

> ESP32-C2 和 ESP32-C61 需通过 ESP-IDF 组件方式使用，不在 Arduino SDK 支持范围内。

## 快速开始

### 方式一：PlatformIO（推荐）

#### 1. 添加依赖

在项目的 `platformio.ini` 中：

```ini
[env:esp8266]
platform = espressif8266
board = esp12e
framework = arduino

lib_deps = https://github.com/ThingBoot/thingboot-device-esp-arduino-sdk.git
```

默认即为 WiFi 联网（base 库自动链接）。需要以太网 / GSM 时见下文「联网扩展（addon）」；调试日志无需开关，注册 `device.onDebug` 回调即输出。

#### 2. 包含头文件

```cpp
#include <Arduino.h>
#include "ThingBootSDK.h"
```

#### 3. 编写应用

```cpp
ThingBootDevice device;

void setup() {
    Serial.begin(115200);

    // 设置产品信息（在芯步控制台获取）
    device.setProduct("your-product-key", "your-product-secret",
                      "your-board", "your-mcu", "your-firmware-version");

    // 注册平台命令回调（首参为消息 ID mid，应答时原样传回）
    device.Order.onOrder([](const char* mid, JSONVar data) {
        Serial.print("收到命令: ");
        Serial.println(JSON.stringify(data));
        device.Order.replyMessage(mid, "{\"result\":\"ok\"}");
    });

    // 初始化 SDK（连接网络、登录平台等）
    device.setup();
}

void loop() {
    device.loop();  // 维持 SDK 主循环、心跳、重连等
}
```

### 运行模式与重启

`setMode()` 设置期望运行模式，是否重启由应用决定，SDK 不自动重启：

- 在 `device.setup()` **之前**调用：指定本次系统初始化使用的模式，无需重启。
- 在 `device.setup()` **开始之后**调用：只登记下次启动的一次性请求，不改变当前生效模式，也不切换 AP、BLE、网络或私有化子系统。
- 多次设置但尚未应用时，最后一次请求生效。
- `getMode()` 返回当前实际生效模式；运行期设置后、重启前仍返回旧模式。

```cpp
// setup() 前：本次初始化进入 config
device.setMode("config");
device.setup();
```

```cpp
// 系统运行中：当前模式不变，仅下次启动进入 platform
device.setMode("platform");

// 完成应答和数据保存后，由应用自行选择重启时机
device.restart();
```

### 方式二：Arduino IDE

1. 从 [Release 页面](https://github.com/ThingBoot/thingboot-device-esp-arduino-sdk/releases) 下载对应版本的 `dist.zip`。
2. 解压后得到 `include/`、`lib/`、`examples/` 等目录。
3. 在 Arduino IDE 中选择 **项目 → 加载库 → 添加 .ZIP 库...**，或手动将文件夹复制到 `文档/Arduino/libraries/ThingBootSDK/`。
4. 根据目标板选择对应架构的 `.a` 文件：
   - ESP8266：`lib/libthingboot_device_esp8266.a`
   - ESP32：`lib/libthingboot_device_esp32.a`
5. 将选中的 `.a` 文件重命名为 `libThingBootSDK.a`，放入库目录的 `src/` 下。
6. 在库目录下创建 `library.properties`：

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

7. 打开示例 **文件 → 示例 → ThingBootSDK → BasicUsage**，编译上传。

> Arduino IDE 仅建议用于快速体验；联网扩展（以太网/GSM addon）需要配合 `platformio.ini` 才能灵活启用。

## 目录结构

```plain
lib/thingboot-device-esp-arduino-sdk/
├── include/
│   └── ThingBootSDK.h            # 公共 API 头文件
│   └── ThingBootSDK/             # 按模块拆分的公共头文件
├── lib/
│   ├── libthingboot_device_esp8266.a            # base 库（按芯片区分，自动链接）
│   ├── libthingboot_device_esp32.a
│   ├── libthingboot_addon_net_ether_esp8266.a   # addon 库（以太网，按需）
│   ├── libthingboot_addon_net_gsm_esp8266.a     # addon 库（GSM，按需）
│   ├── libthingboot_addon_bridge_esp8266.a      # UART/SPI Bridge addon（按需）
│   └── ...                       # 其余芯片的 base + addon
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

## 工程与产测 AP

`device.Network.ignoreEngineering(true)` 可在 setup 前忽略 SDK 内置官方工程 AP，品牌 AP 与显式注册的产测 AP 仍正常识别。产测 AP 在 `device.setup()` 前注册，最多 5 个，按完整 SSID 精确匹配；重复 SSID 会更新密码和功能码：

```cpp
device.Network.addTestAP("FACTORY-A01", "12345678", "A01");
// 进入产测模式后可读取功能码：device.Network.getTestCode()
```

## 联网扩展（addon）

联网与 Mesh 扩展采用 addon 模型：base 库内含 WiFi 与平台能力，以太网 / GSM / BLE 为独立 addon 库，按需启用。两步：

1. 在 `platformio.ini` 的 `build_flags` 打开开关，`extra_script.py` 会追加链接对应 addon 库：
   - `-DTBD_ETHER` → `libthingboot_addon_net_ether_<芯片>.a`（以太网 W5500）
   - `-DTBD_GSM` → `libthingboot_addon_net_gsm_<芯片>.a`（4G Cat.1 ML307）
   - `-DTBD_BLE` → `libthingboot_addon_net_ble_<芯片>.a`（BLE 主从与邻接转发）
   - `-DTBD_BRIDGE` → `libthingboot_addon_bridge_<芯片>.a`（UART/SPI 字节桥接）
2. 在代码中 `device.setup()` 之前调用安装函数注册驱动（成员写法为自由函数 `tb_addon_net_*_install()` 的转发版，等价）。

W5500 以太网需要完整的 SPI 配置；SCK/MISO/MOSI 为 `-1` 时使用框架默认引脚，RST 为 `-1` 时表示不使用硬复位：

```cpp
TbEthernetConfig ethernet;
ethernet.driver = TB_ETHERNET_DRIVER_W5500;
ethernet.spi.sck = 12;
ethernet.spi.miso = 13;
ethernet.spi.mosi = 11;
ethernet.spi.cs = 10;
ethernet.spi.rst = 14;
// 当前 Arduino W5500 使用默认 SPI 主机和轮询，irq 保持 -1。
device.Network.installEthernet(ethernet);
```

GSM 在 install 时一次设置模组、串口、APN 和电源控制。串口需在 install 前完成 `begin()`；`uart.baud = 0` 表示自动协商，`enable_pin = -1` 表示不控制电源：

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

BLE 不需要硬件配置：

```cpp
device.Network.installBLE();       // BLE 主从组网
```

配置非法时 install 返回 `ERR_NETWORK_CONFIG_INVALID`（20007），未知芯片返回 `ERR_NETWORK_CHIP_UNKNOWN`（20001）。未安装驱动时调用相关 `Network` 接口返回 `ERR_NETWORK_DRIVER_MISSING`（20002）。多个 addon 可同时启用。BLE 仅支持 ESP32、ESP32-S3、ESP32-C3、ESP32-C6，不支持 ESP8266 和 ESP32-S2。

## BLE 本地配置（addon）

启用 `-DTBD_BLE` 并调用 `device.Network.installBLE()` 后，Mesh 使用 Mesh 网络层、原生 SAR 与可靠单播，BLE 配网保留独立 GATT 通道。普通未绑定 IP 设备在 WiFi 初始化前被动扫描 4 秒标准 iBeacon 入口广播，UUID 为 `04D4BCBB-B3FA-4B94-BAD0-D2166CF564F1`，首次识别即进入本次配置模式，不鉴权、不应答、不写存储；未命中后停止 BLE。安全、显式配置、WiFi 验证和产测模式不执行该扫描，已有上级关系的子设备与 BLE 网关继续 Mesh 启动；经典 ESP32、S3、C3、C6 可在主角色下保持 WiFi/MQTT 与 BLE 共存，主从单播使用 TTL=0。系统按钮不再通过长按清除 gateway/master 绑定，解绑与换绑走平台鉴权或配置通道。

安装 BLE addon 时配置模式只开放 BLE GATT，未安装时回退 AP 配网热点，两者不同时开放。配置模式仅由显式请求、启动入口广播，或“仅 WiFi + 未配置工作台 + 开机联网失败”触发，`device ID = 0` 本身不构成入口，运行中断网不热切换。`child_scan` 同时开放入网与发现，配置候选经异步 `child_found` 上报；`action="mesh"` 通过 prepare/secure/commit/abort 完成 GATT provision，使用 P-256/ECDH 与 AES-CCM 保护 NetKey/AppKey，DevKey 由子设备生成。网关地址为 `0x0001`，子设备从 `0x0002` 递增，删除后重入网分配新短地址；config 候选必须 provision，已有节点才使用 `TOPIC_BIND`。仅配置广播使用 `TBC-<设备ID>` 名称（无设备 ID 时回退 `TBC-<MAC 后 3 段>`）和配置服务 UUID。

### GATT 服务

| 用途 | UUID |
|---|---|
| 配置服务 | `00004643-0000-1000-8000-00805f9b34fb` |
| 设备信息（read） | `00004649-0000-1000-8000-00805f9b34fb` |
| 命令（write） | `00004d43-0000-1000-8000-00805f9b34fb` |
| 请求正文（write） | `00005444-0000-1000-8000-00805f9b34fb` |
| 状态与应答（notify） | `00005453-0000-1000-8000-00805f9b34fb` |

设备优先协商 MTU 512；客户端仍必须按当前 ATT MTU-3 分包，不得假设手机端一定支持大包。

### 请求流程

1. 读取信息特征，确认协议版本、MAC、激活状态和配置状态。
2. 订阅状态特征。
3. 向命令特征写入命令头（UTF-8 JSON，单次完整写入）：

```json
{"v":1,"mid":"a1b2c3d4","method":"POST","action":"wifi","len":38}
```

4. 将请求正文作为原始 JSON 字节流写入数据特征，按 MTU 分包；`len` 是全部正文字节数。GET 请求 `len=0`，不写数据特征。
5. 从通知特征接收应答流。流格式为：一行应答头 JSON + `\n` + `len` 字节原始响应正文。响应头示例：

```json
{"v":1,"mid":"a1b2c3d4","code":200,"msg":"ok","len":2}
```

异步状态事件使用同一流格式，头部含 `event/status/state`，正文为状态 JSON：

```json
{"v":1,"event":"status","state":"activated","len":31}
```

### action

BLE 与 AP HTTP 配网共用同一套本地配置逻辑：

- `info`：查询设备、MAC、WiFi、IP、工作台和配置状态
- `wifi`：GET 查询当前网络；POST 按 `slot=0~4` 保存或删除凭据，不立即连接
- `mesh`：POST prepare/secure/commit/abort，完成 Mesh GATT provision
- `complete`：保存 bench 并重启验证五组 WiFi
- `network` / `mode` / `device`：读写产品配置映射
- 空 action：GET 读取 `id/key/secret/bench/gateway/network/timezone`（与 AP 热点行为一致）；POST 写 master/gateway/bench/timezone
- `ether`：查询或连接以太网
- `restart`：延时重启

未激活设备不允许写入非零 `master/gateway`，公开接口返回 `ERR_SYSTEM_DEVICE_NOT_ACTIVATED`（10012）。配置通道与接入码无关：接入码是开发者研发配额凭证，只能在固件编译期经 `setActiveCode()` 设置，不开放任何外部写入入口；量产设备联网后由 reg 流程按 MAC 自动激活，客户端观察 `status` 事件（`idle`/`activating`/`activated`）即可获知激活结果。

> `TBD_DEBUG` 已废弃：v1.3 起调试日志恒带于库中，注册 `device.onDebug` 回调即可输出，无需任何编译宏。

## 配置同步

- `saveConfig/resetConfig/clearConfig` 只负责本地持久化，不触发 `onConfig`；`onConfig` 仅表示平台通过 config/server 主动写入并成功，SDK 继续按原规则回复同 mid 结果。
- `reportConfig(name, value)` 由 SDK 自动生成 mid；`reportConfig(name, value, mid)` 用于调用方自行关联 ACK。两种形式均保留 JSON 类型并发布 `{name:value}`，返回 true 仅表示发布路径接受，不自动保存或等待 ACK。
- `onConfigAck` 仅在 config/server 含非空 mid 且完全缺少 data 时触发，不触发 `onConfig`，也不产生第二条应答。显式 `data:null`、空 mid 或缺 mid 不视为有效 ACK。mid 用于关联一次上报，不是配置版本号；应用负责在途 mid 唯一性和 revision。

## Bridge（addon）

UART/SPI 字节桥接使用独立 addon：`build_flags` 加 `-DTBD_BRIDGE`，并在 `device.setup()` 前调用 `tb_addon_bridge_install()`，再使用 `device.Bridge.setupUart()` 或 `setupSpi()`。未安装时调用 Bridge 接口返回 `ERR_NETWORK_DRIVER_MISSING`，base 不编译 Bridge 实现。

## 网关（addon）

网关类产品（子设备表维护 + 平台消息转发，与传输层无关）：`build_flags` 加 `-DTBD_GATEWAY`，并在 `device.setup()` 前调用 `device.Gateway.install(maxChildren)` 显式指定产品允许的最大子设备数（自由函数 `tb_addon_gateway_install(maxChildren)` 的转发版；install 即角色，表空间按该容量分配），再用 `device.Gateway.onChildOrder()` 注册子设备命令回调。详见官方文档「网关」章节。

> **ESP8266 1MB Flash 机型注意**：网关 addon 依赖 LittleFS 存储子设备表，1MB 机型将无法支持 OTA，请勿用于需要 OTA 的产品。
>
> LittleFS 框架库依赖由 SDK 的 extra_script 在开启 `-DTBD_GATEWAY` 时自动注入（lib_deps），无需在工程中显式 `#include <LittleFS.h>`；若构建日志出现 `LittleFS 依赖注入失败` 警告，请在主源码中显式包含该头文件兜底。

## 第三方开源软件声明

本 SDK 基于以下开源项目构建（除 Arduino 核心库外），其授权协议独立于本 SDK 的商业条款：

| 项目 | 仓库 | 许可证 |
|---|---|---|
| ArduinoHttpClient | https://github.com/arduino-libraries/ArduinoHttpClient | Apache-2.0 |
| cJSON | https://github.com/DaveGamble/cJSON | MIT |
| PubSubClient | https://github.com/knolleary/pubsubclient | MIT |

用户需确保最终固件符合所使用开源组件的许可证要求。芯步不对第三方开源组件的许可证合规性承担责任。

## 授权与计费

- **SDK 免费开放**：开发者可免费下载、编译、开发，不限开发人数和编译次数。
- **每年 100 台免费接入**：每个开发者帐号每年可免费接入 100 台设备（覆盖开发样机量），设备在 [芯步控制台](https://console.thingboot.com) 注册即可接入。
- **量产阶段计费**：产品进入量产阶段后，由工厂支付平台接入费；开放平台 API 调用（可选，主要面向终端客户）按量计费。
- **购买与咨询**：联系 `license@thingboot.com` 或通过芯步控制台。

## 技术支持

- 技术支持：`support@thingboot.com`
- 销售授权：`license@thingboot.com`
- 官方文档：[docs.thingboot.com](https://www.thingboot.com/document/fb9d5f99e09c8673/)

---

**版权所有 © 2026 芯步（ThingBoot）科技有限公司。保留所有权利。**
