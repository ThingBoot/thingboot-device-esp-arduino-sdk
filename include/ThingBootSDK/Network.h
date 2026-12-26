#ifndef THINGBOOT_SDK_NETWORK_H
#define THINGBOOT_SDK_NETWORK_H

class ThingBootDevice;

enum TbEthernetDriverType : uint8_t {
    TB_ETHERNET_DRIVER_W5500 = 0
};

enum TbEthernetSpiHost : uint8_t {
    TB_ETHERNET_SPI_HOST_DEFAULT = 0,
    TB_ETHERNET_SPI_HOST_SPI2,
    TB_ETHERNET_SPI_HOST_SPI3
};

struct TbEthernetSpiConfig {
    int8_t sck;
    int8_t miso;
    int8_t mosi;
    int8_t cs;
    int8_t rst;
    int8_t irq;
    TbEthernetSpiHost host;
    uint32_t frequency_hz;
    uint32_t poll_period_ms;
};

struct TbEthernetConfig {
    uint16_t struct_size;
    TbEthernetDriverType driver;
    union {
        TbEthernetSpiConfig spi;
    };

    TbEthernetConfig() : struct_size(sizeof(TbEthernetConfig)), driver(TB_ETHERNET_DRIVER_W5500)
    {
        spi.sck = -1;
        spi.miso = -1;
        spi.mosi = -1;
        spi.cs = -1;
        spi.rst = -1;
        spi.irq = -1;
        spi.host = TB_ETHERNET_SPI_HOST_DEFAULT;
        spi.frequency_hz = 8000000;
        spi.poll_period_ms = 1000;
    }
};

enum TbGsmDriverType : uint8_t {
    TB_GSM_DRIVER_ML307 = 0
};

struct TbGsmUartConfig {
    Stream* serial;
    uint32_t baud;
};

struct TbGsmConfig {
    uint16_t struct_size;
    TbGsmDriverType driver;
    TbGsmUartConfig uart;
    const char* apn;
    int8_t enable_pin;
    bool enable_active_low;

    TbGsmConfig() : struct_size(sizeof(TbGsmConfig)), driver(TB_GSM_DRIVER_ML307),
        apn("cmnet"), enable_pin(-1), enable_active_low(true)
    {
        uart.serial = nullptr;
        uart.baud = 0;
    }
};

// ---- 联网 addon 安装函数（链接对应 addon 后，在 device.setup() 前调用）----
// 返回 ERR_OK 成功；ERR_NETWORK_ABI_MISMATCH 表示 addon 与 base 或配置结构版本不一致。
uint16_t tb_addon_net_ether_install(const TbEthernetConfig& config);
uint16_t tb_addon_net_gsm_install(const TbGsmConfig& config);
uint16_t tb_addon_net_ble_install();

class ThingBootNetwork {
private:
    ThingBootDevice* _device;

public:
    ThingBootNetwork(ThingBootDevice* device = nullptr) : _device(device) {}

    // addon 安装（自由函数 tb_addon_net_*_install() 的成员转发版，完全等价）。
    // Ethernet/GSM 在 install 时完成配置校验和复制，无需再调用其他配置接口。
    uint16_t installEthernet(const TbEthernetConfig& config) { return tb_addon_net_ether_install(config); }
    uint16_t installGSM(const TbGsmConfig& config) { return tb_addon_net_gsm_install(config); }
    uint16_t installBLE() { return tb_addon_net_ble_install(); }

    // 获取当前网络信息
    // Get current network information
    JSONVar getNetworkInfo();

    // 设置首次联网延迟并持久化到 ROM（秒，0=不延迟，最大 3600，超出按 3600 处理）
    // 每次启动最多等待一次，后续重连仍保持默认 10 秒间隔；等待期间不阻塞主循环
    void setNetworkDelay(uint32_t seconds);

    // 忽略 SDK 内置工程 AP；品牌信息中的工程 AP 仍按原规则识别。
    void ignoreEngineering(bool ignore = true);

    // 在 device.setup() 前注册产测 AP，最多 5 个；重复 SSID 更新密码和功能码。
    bool addTestAP(const char* ssid, const char* psk, const char* code);

    // 当前产测功能码；未进入产测模式时返回空字符串。
    String getTestCode();

    // 网络变化回调（主循环上下文触发）
    // event：NETWORK_EVENT_OFFLINE 网络断开 / NETWORK_EVENT_ONLINE 网络就绪 /
    //        NETWORK_EVENT_TYPE_CHANGED 联网类型切换
    // type：网络类型 "wifi"/"ether"/"gsm"；OFFLINE 时为断开前的网络类型
    // 未注册不触发
    // Network change callback (fired in the main loop context)
    void onNetworkChange(std::function<void(NETWORK_EVENT event, const char* type)> callback);


    // 连接 WiFi
    // Connect to WiFi
    void connectWiFi();
    bool connectWiFi(const char* ssid, const char* psk);
    void disconnectWiFi();
    void clearWiFiConfig();
    bool addWiFiConfig(const char* ssid, const char* psk);
    bool addWiFiConfig(const char* ssid, const char* psk, uint8_t pos);
    bool updateWiFiConfig(const char* ssid, const char* psk);
    bool deleteWiFiConfig(const char* ssid);
    bool deleteWiFiConfig(uint8_t pos);
    JSONVar getWiFiConfig();

    // ---- 以太网（需链接 addon_net_ether 并调用 installEthernet(config)；
    // 未注册驱动时方法为空操作/返回空串/false）----
    // 尝试连接以太网
    // Try to connect Ethernet
    String tryConnectEthernet();

    // 连接以太网
    // Connect Ethernet
    bool connectEthernet();

    // 断开以太网
    // Disconnect Ethernet
    void disconnectEthernet();

    // ---- GSM/4G（需链接 addon_net_gsm 并调用 installGSM(config)；
    // 未注册驱动时方法为空操作/返回空串/false）----
    // 尝试连接 GSM
    // Try to connect GSM
    String tryConnectGSM();

    // 启动 GSM 非阻塞连接；已在线或正在连接时返回 true。
    // 最终结果通过 getNetworkInfo() 和 onNetworkChange() 获取。
    bool connectGSM();

    // 断开 GSM
    // Disconnect GSM
    void disconnectGSM();

};

#endif
