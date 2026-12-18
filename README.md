# esp32-bsp
基于ESP-IDF,包含LED/OLED/AS5600/MCPWM电机驱动
# esp32-bsp

基于 ESP-IDF 的板级支持包，包含 LED / OLED / AS5600 / MCPWM 电机驱动。

## 功能模块

| 模块 | 说明 | 接口 |
|------|------|------|
|  led | LED 控制 | GPIO |
| oled | SSD1306 128x64 | I2C |
| as5600 | 磁编码器，12bit 角度读取 | I2C |
| motor_driver | 直流电机驱动 | MCPWM |

## 硬件环境

- MCU: ESP32-WROOM-32
- 开发板: esp32
- IDF 版本: 6.0.2
- 编译器: xtensa-esp32-elf

### 1. 克隆仓库

```bash
git clone https://github.com/foc-mcu/esp32-bsp.git
cd esp32-bsp
esp32-bsp/
├── bsp/                 # 板级驱动
│   ├── led/
│   ├── oled/
│   ├── as5600/
│   └── motor_driver/
├── components/          # 第三方组件
├── main/                # 主程序入口
├── CMakeLists.txt
└── sdkconfig.defaults   # 默认配置
