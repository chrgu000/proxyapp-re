# 01 · 二进制清单

证据：`re/scripts/inventory.py` → `re/inventory/summary.json`（`otool -l/-L/-ov`、`nm -m`）；
函数数与入口：zword `preview-function-inventory` / `decompile --entry`（`re/scripts/decompile_key.py`）。

| 二进制 | 大小 | cryptid | 入口 | 函数数* | 扩展点 / Principal |
|---|---|---|---|---|---|
| `ProxyApp`（主程序） | 8,227,904 | 0 | `0x10017f50c` | 27,095 | —（`UIApplicationMain` → `AppDelegate`） |
| `PlugIns/PacketTunnel.appex/PacketTunnel` | 9,057,280 | 0 | `0x10053ae94` | 30,969 | `com.apple.networkextension.packet-tunnel` / `PXPacketTunnelProvider` |
| `PlugIns/Intents.appex/Intents` | 3,058,000 | 0 | `0x1001a2054` | 6,847 | `com.apple.intents-service` / `IntentHandler` |
| `PlugIns/Today.appex/Today` | 905,472 | 0 | `0x10006dcd4` | 4,505 | `com.apple.widget-extension` / `TodayViewController` |
| `PlugIns/WidgetExtension.appex/WidgetExtension` | 406,144 | 0 | — | — | `com.apple.widgetkit-extension`（SwiftUI） |
| `Extensions/Shortcuts.appex/Shortcuts` | 159,712 | 0 | `0x10000dd7c` | 490 | AppIntents |
| `Frameworks/libswift_Concurrency.dylib` | 417,072 | 0 | — | — | 系统 Swift 运行时，非自有代码 |

\* zword discovery-only 计数（`runtime_table` 证据：`macho_function_starts` + ObjC 元数据），含未命名函数；不是 sweep 全量结果。

## 依赖要点

- 主程序（55 库）：UIKit、NetworkExtension、BackgroundTasks、StoreKit、WebKit、JavaScriptCore、CloudKit、WidgetKit、Intents/IntentsUI、MessageUI、MultipeerConnectivity、Photos/PhotosUI、SafariServices、`libsqlite3`、`libz`、Swift 运行时。
- PacketTunnel（44 库）：NetworkExtension、Network、CFNetwork、Security、`libsqlite3`、`libz`、`libresolv`（DNS）、Swift 运行时。无 UIKit 业务依赖（仅框架链接）。
- Today：NotificationCenter、NetworkExtension、UIKit（无 SwiftUI）。
- WidgetExtension：SwiftUI + WidgetKit + AppIntents（Swift 写的 widget）。
- Intents：Intents、CloudKit、Social、WebKit、JavaScriptCore（配置/订阅处理）。
- Shortcuts：AppIntents、WidgetKit、NetworkExtension。

完整库列表见 `re/inventory/<二进制>.json` 的 `linked_libraries`；符号见同名 `.symbols.txt`。

## 语言构成（推断，待验证）

- 主程序 / PacketTunnel / Intents：Objective-C + 内嵌 C++（类名前缀 `PX*`、`ADNS*`、`AWG*`；见 `re/inventory/*.symbols.txt`）。
- WidgetExtension / Shortcuts：Swift（SwiftUI / AppIntents）。
- 判据：`otool -ov` ObjC 类名 + Swift 运行时库链接。未做 `nm` 按语言分类统计，见 `04-findings.md`。
