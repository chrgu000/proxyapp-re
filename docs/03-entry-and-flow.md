# 03 · 入口与启动流程

依据：zword `decompile --entry`（`re/decompiled/<二进制>/entry.c`）与 `-[AppDelegate application:didFinishLaunchingWithOptions:]`（`0x100094f1c`）。

## 主程序

```
entry 0x10017f50c
  → objc_autoreleasePoolPush()
  → NSStringFromClass(AppDelegate)   // g_100751d80
  → UIApplicationMain(x0, x1, 0, @"AppDelegate")
```

`-[AppDelegate application:didFinishLaunchingWithOptions:]`（`0x100094f1c`，456 字节）开头：

1. `[NSProcessInfo processInfo]` → `isMacCatalystApp` 检测（Mac Catalyst 判断）。
2. `[NSUserDefaults standardUserDefaults]` 读取默认设置。
3. 其余见伪代码文件（zword 置信度 medium：30 个调用参数为推断）。

## 扩展

| 二进制 | 入口 | 行为 |
|---|---|---|
| PacketTunnel `0x10053ae94` | `NSExtensionMain()` 尾调用 | 系统创建 `PXPacketTunnelProvider`（`Info.plist` Principal） |
| Today `0x10006dcd4` | `NSExtensionMain()` | `TodayViewController` |
| Intents `0x1001a2054` | `NSExtensionMain()` | `IntentHandler` |
| Shortcuts `0x10000dd7c` | `NSExtensionMain()` | AppIntents |

## 运行时数据流（推断，待伪代码验证）

```
主程序 UI（PX*ViewController）
  → 写配置到 App Group 共享容器（未验证：未查 entitlements）
  → NETunnelProviderManager（NetworkExtension）启动 PacketTunnel
PacketTunnel：PXPacketTunnelProvider
  → 解析 default.conf 格式配置 → 规则引擎（[Rule] 首匹配）
  → DNS（ADNS*）→ 转发（PROXY 策略经代理服务器 / DIRECT 直连）
订阅：BGTask（subscribe/config/module）→ 远程拉取 → 写回配置
```

验证路径：伪代码 `PXPacketTunnelProvider` 的 `startTunnelWithOptions:completionHandler:`、`+[NETunnelProviderManager ...]` 调用点、`ADNSRequest` 类（见 `04-findings.md` TODO）。
