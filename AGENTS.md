# 交接：ProxyApp 2.2.93 逆向

## 先读

1. `docs/00-overview.md` — 结论与索引
2. `docs/01-binaries.md` — 7 个 Mach-O 清单（大小/入口/函数数/依赖）
3. `docs/02-config-format.md` — 配置格式
4. `docs/03-entry-and-flow.md` — 入口与启动流程
5. `docs/04-findings.md` — 已验证事实 vs 推断 + 待深挖 TODO（**从这里接手**）

## 产物

- `decompiled/<二进制>/`：zword 反编译伪代码 `.c`（文件名含地址，如 `0x100094f1c_-_AppDelegate_...c`，另有 `entry.c`、`functions.json`）。**不是可编译代码**，仅伪代码。
- `inventory/`：`summary.json` + 每二进制 `.json`/`.symbols.txt` + 各 `Info.plist` 的 JSON。
- `scripts/inventory.py`、`scripts/decompile_key.py`：可复现脚本（依赖 `otool`/`nm`/`zword` CLI；zword 样本须在 `/Users/George/zword/samples/proxyapp/`，见脚本 `SRC`）。
- `extracted/`：解密版 IPA 解压产物（`cryptid=0`，可直接 `otool`/`strings`）；`Payload/` 为旧解压，可对比。

## 关键事实

- Bundle ID `com.exampleauthor.ProxyApp`，版本 2.2.93；iOS 代理客户端，主程序 + 5 扩展（PacketTunnel 是真正的 VPN 隧道，`PXPacketTunnelProvider`）。
- 解密源：`decrypted/ProxyApp-2.2.93-decrypted.ipa`（全部 `cryptid=0`）；根目录同名 IPA 为加密版（`cryptid=1`），勿用。
- 配置：INI 风格，`[General]/[Rule]/[Host]/[URL Rewrite]`；默认示例 `extracted/Payload/ProxyApp.app/default.conf`。

## 工具

- `zword` CLI（`/Users/George/AICoding/tools/bin/zword`）：`preview-function-inventory` 列函数、`decompile <path> --store re/.zword -- <地址|名称>` 反编译、`--entry` 取入口。MCP：`zword`（`import_artifact` 需路径在 `/Users/George/zword/samples/` 内）。
- `otool -l/-L/-ov`、`nm -m`、`strings`、`plutil -p`、`codesign -d --entitlements :-`。
- REA MCP 也可用（`tools.rea.open_binary`）。

## 坑

- `zword decompile` 的 `--store` 必须在 `--` 之前；按地址反编译最稳。
- zword 伪代码置信度多为 medium：调用参数常为推断，`extern uint64_t g_*` 需对照 `nm`/`otool -ov` 补类型。
- `inventory.py` 的 `objc_classes` 启发式解析有地址噪音，以 `.symbols.txt` 为准。
