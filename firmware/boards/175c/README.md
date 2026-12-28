# MotoNav 1.75C 专用固件

版本：`7.12.10-phone.8-175c.1`。仅适用 Waveshare ESP32-S3-Touch-AMOLED-1.75C（466×466，32MB Flash，8MB OPI PSRAM）。

[1.75/1.75C 接口对比](../../../docs/HARDWARE-175-VS-175C.md)。此目标共用 `../175/MotoNav` 源码，编译时必须定义 `MOTONAV_BOARD_175C=1`。不要直接按原 `175` 参数编译并将文件改名为 1.75C。

## 构建

安装 Arduino CLI 和 `esp32:esp32@3.3.10` 后，在仓库根目录执行：

```powershell
.\firmware\build.ps1 -Board 175c
```

Linux/macOS 或已有 Python 3 的 Windows：

```sh
python3 firmware/build.py --board 175c
```

两个入口都支持指定 CLI 和配置文件。PowerShell 使用 `-CliPath` / `-ConfigFile`，Python 使用 `--cli` / `--config-file`。输出为 `firmware/dist/175c/panel0/`，含完整镜像、应用镜像、分区 CSV、SHA256 清单。

## 烧录

首次安装或从旧 16MB 分区切换时，备份需要保留的数据，使用完整镜像 `*_full_0x0.bin` 写入 **0x0**。完整镜像包含引导程序、32MB 分区表和应用，不能仅刷应用来完成分区迁移。

只有已安装本目标相同分区布局时，才可将 `*_app_0x10000.bin` 写入 **0x10000**。完整安装将覆盖程序和设置。必须确认实际板型为 1.75C，不适用普通 1.75、1.85B 或 M5Stack。

BOOT 短按一次调暗，再按一次恢复手机设定的亮度。手机 APK 沿用现有协议，无需因引脚更改重新打包。

## 实机验收

1. USB 上电后开机画面正确，无黑屏、花屏和持续重启；串口版本以 `175c.1` 结尾。
2. 横向/纵向触摸能切换页面，无轴向颠倒、乱触或漏触。
3. BOOT 按键调暗/恢复，手机调亮度、配对与掉线重连正常。
4. 电池/USB 状态与实际相符；确认外接电源时不会误触发闲置关机。
5. 先测试模拟导航，再在安全条件下验证真实导航。

编译成功不能替代以上实机验收。
