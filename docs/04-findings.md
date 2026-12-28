# 04 · 事实、推断与待深挖

## 已验证（有地址/文件证据）

- 解密版 IPA 全部 7 个 Mach-O `cryptid=0`；原版主程序 + PacketTunnel `cryptid=1`（`otool -l`）。
- 主程序入口 `0x10017f50c` → `UIApplicationMain(..., @"AppDelegate")`。
- 扩展 Principal：`PXPacketTunnelProvider`、`IntentHandler`、`TodayViewController`（各 `Info.plist`）。
- `default.conf` 702 行，4 节，规则统计：DOMAIN-SUFFIX 560 / IP-CIDR 23 / DOMAIN 19 / DOMAIN-KEYWORD 10 / GEOIP 1 / FINAL 1。
- BGTask 标识：`subscribe`、`config`、`module`（`Info.plist`）。
- 反编译产物 111 个 `.c`（入口 ×5 + 每二进制前 25 个命名 ObjC 函数），3424 行；zword 置信度多为 medium（调用参数推断）。

## 推断（未反编译确认）

- 规则引擎为首匹配顺序执行；`FINAL` 兜底。
- 主程序与 PacketTunnel 通过 App Group 共享配置（未查 `.entitlements`）。
- 配置解析器在 PacketTunnel（而非主程序）中；`ADNS*` 为 DNS 层、`PX*` 为 UI/隧道层。
- WidgetExtension / Shortcuts 为 Swift；其余 ObjC+C++。

## 待深挖（给下一个 agent，按优先级）

1. **规则引擎**：在 `re/decompiled/PlugIns__PacketTunnel.appex__PacketTunnel/functions.json` 中按名找 `Rule` / `Config` 类，反编译其解析与匹配函数；核对 `no-resolve`、`AND`/`OR` 语义。
2. **隧道启动**：反编译 `-[PXPacketTunnelProvider startTunnelWithOptions:completionHandler:]` 与 `stopTunnelWithReason:`。
3. **App Group / entitlements**：`codesign -d --entitlements :- re/extracted/Payload/ProxyApp.app`；确认共享容器路径与配置文件名。
4. **订阅拉取**：反编译 `isSubscribeURL` 的调用者与 `BGTask` 注册函数（`BGTaskScheduler`）。
5. **全量 sweep**：`zword start_sweep` / `prepare_sweep` 后用 `functions` 导出全部 27k+31k 函数，批量 `decompile`；当前仅前 25 个命名函数。
6. **C++ 符号分类**：`nm -m` 按 `_ZN` / `_Z` 前缀统计 C++ 类，补 `01-binaries.md` 语言构成。
7. **WidgetExtension 入口**：补 `decompile --entry`（本次未生成，见 `re/scripts/decompile_key.py` 的 TARGETS 漏项）。


## 已知缺陷

- `re/scripts/decompile_key.py` 首次运行的 `zword decompile ... -- fn --store` 参数顺序错误导致空伪代码，已修复（`--store` 在 `--` 之前、按地址反编译）；重跑后非空。
- `inventory.py` 的 `objc_classes` 用 `otool -ov` 的 `name` 行启发式解析，含少量地址噪音（如 `(0x1000183c8)`）；以 `symbols.txt` 为准。
