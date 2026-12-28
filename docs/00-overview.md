# ProxyApp 2.2.93 逆向总览

> 目标：把解密后的 IPA 逆向成文档 + 反编译伪代码（C），交给下一个 agent 继续开发。
> 证据来源：`decrypted/ProxyApp-2.2.93-decrypted.ipa`（已验证全部 `cryptid=0`），工具：zword（MCP + CLI）、REA、Apple `otool`/`nm`/`strings`/`plutil`。
> 工具链脚本：`re/scripts/inventory.py`（清单）、`re/scripts/decompile_key.py`（关键函数反编译）。

## 结论先行

- 这是一个 **iOS 代理客户端**（Bundle ID `com.exampleauthor.ProxyApp`，版本 2.2.93），不是 SwiftUI 单体：主程序 + 5 个扩展，全部 Objective-C / C++ 混合，含内嵌 C++ 代理核心（类名如 `PX*`、`ADNSRequest`、`ALPN`、`AWGTag`）。
- 主程序负责 UI、配置编辑、订阅管理、App Group 数据共享；`PacketTunnel` 扩展（`PXPacketTunnelProvider`）负责真正的 VPN 隧道、DNS、规则匹配与转发。
- 配置格式是 INI 风格的 `default.conf`（`[General]` / `[Rule]` / `[Host]` / `[URL Rewrite]`，702 行），支持订阅远程拉取（`BGTaskScheduler` 标识 `com.exampleauthor.ProxyApp.subscribe` 等 4 个后台任务）。

## 结构

```
re/
├── AGENTS.md                 # 交给下一个 agent 的交接说明（先读这个）
├── docs/                     # 本文档集
├── scripts/                  # 可复现的清单/反编译脚本
├── inventory/                # 每个二进制的 JSON 清单 + symbols.txt + Info.plist JSON
├── decompiled/               # zword 反编译伪代码 .c（按二进制分目录，文件名含地址）
├── extracted/                # 解密版 IPA 解压产物（re/extracted/Payload/ProxyApp.app/）
├── Payload/                  # 旧解压产物（已解密，cryptid=0，可与 extracted 对比）
└── decompiled_setupTableViewManager.c   # 早期单函数反编译（历史遗留）
```

## 文档索引

| 文档 | 内容 |
|---|---|
| `00-overview.md` | 本页：结论、结构、索引 |
| `01-binaries.md` | 7 个 Mach-O 二进制的清单：大小、入口、cryptid、依赖库、函数数 |
| `02-config-format.md` | `default.conf` 格式与各节含义（从二进制 strings + default.conf 交叉验证） |
| `03-entry-and-flow.md` | 入口函数与启动流程（`UIApplicationMain` → `AppDelegate` → `PXPacketTunnelProvider`） |
| `04-findings.md` | 已验证事实、未验证猜测、待深挖清单（给下一个 agent 的 TODO） |

## 关键数据

- 解密版 IPA：`decrypted/ProxyApp-2.2.93-decrypted.ipa`（24 MB），原版 33 MB。
- 全部 7 个 Mach-O `cryptid=0`（主程序、5 扩展、系统 `libswift_Concurrency.dylib`）。
- 函数总数（zword `preview-function-inventory`，discovery-only，部分）：主程序 27,095、PacketTunnel 30,969、Today 4,505、Intents 6,847、Shortcuts 490。
- 反编译产物：`re/decompiled/` 下 111 个 `.c` 文件（每个二进制入口 + 前 25 个命名 ObjC 函数）。
