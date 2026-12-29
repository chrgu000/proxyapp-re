# ProxyApp iOS 原创客户端设计

日期：2026-12-29  
状态：待用户审阅  
依据：`AGENTS.md`、`docs/00-overview.md`、`docs/01-modules.md`、`docs/02-config-format.md`、`docs/03-flows.md`，以及已确认的讨论结论。

## 1. 目标

做一个原创的 iOS 代理客户端。主程序负责界面、配置、节点和订阅；Packet Tunnel 扩展负责隧道。实现使用 Apple 公开 API 和原创代码。仓库里的 `pseudocode/` 只用来理解行为，不翻译、不复刻其中的类名、界面或控制流。

第一版协议：HTTP、SOCKS5、Shadowsocks、VMess、Trojan、VLESS、Hysteria2。节点模型按协议插件登记，后续新增协议时只加节点类型和编译映射。

## 2. 已确认约束

- 产品范围按文档模块做齐：App、Tunnel、Intents、Today、Shortcuts、Widget，外加脚本任务。
- URL 重写第一版只解析、校验、保存 `[Rewrites]`，不执行改写。
- 转发核心嵌入 sing-box Libbox，不自研各协议栈。
- 第一版验收以模拟器为主：界面、配置、规则、订阅可运行；隧道扩展必须能编译；模拟器上允许隧道启动失败，但错误必须可见。
- 真机连通、签名和 Network Extension 权限放到后续。
- 嵌入 Libbox 后，分发需遵守 sing-box 的 GPL-3.0-or-later。本设计接受这一前提。

## 3. 非目标

- 不复刻任何现有 App 的界面、资源、类名或配置原文。
- 不把 `pseudocode/` 转成工程源码。
- 第一版不做 HTTPS MITM，不执行 URL 重写。
- 第一版不要求模拟器上真正打通 VPN 流量。
- 不把 sing-box JSON 作为用户编辑格式。

## 4. 架构

用户只接触本产品自己的节点模型和 INI 配置。`ProxyCore` 把它们编译成 sing-box 配置，交给隧道扩展里的 Libbox。

```
主程序 / 小组件 / 快捷指令
        │ 读写
        ▼
   App Group 共享容器
        │ 读取
        ▼
 Packet Tunnel 扩展
        │ 编译
        ▼
     Libbox 核心
```

数据流：

1. 用户修改节点、配置或订阅。
2. `ProxyCore` 校验 INI 和节点字段。
3. 校验通过后写入 App Group。
4. 用户打开连接时，主程序通过 `NETunnelProviderManager` 请求启动隧道。
5. 扩展读取共享文件，编译 sing-box 配置并启动 Libbox。
6. 订阅由主程序拉取；成功才覆盖共享配置，失败保留上一份可用配置。

## 5. 工程与 Target

工程放在本仓库根目录，Xcode 多 target，最低 iOS 16，界面 SwiftUI。

| Target | 职责 |
|---|---|
| `ProxyApp` | 主程序：界面、配置、订阅、脚本管理、VPN 开关 |
| `PacketTunnel` | Packet Tunnel 扩展：读共享配置，编译后交给 Libbox |
| `ProxyWidget` | WidgetKit 小组件：连接状态、当前节点、一键开关 |
| `ProxyToday` | Today 扩展：只读状态和开关，不转发流量 |
| `ProxyIntents` | 意图处理：启动、停止、切换隧道，更新订阅 |
| `ProxyShortcuts` | App Intents / 快捷指令定义 |
| `ProxyCore` | 共享包：配置解析、规则预览、节点模型、订阅、配置编译、App Group 读写 |

标识先用本地开发值，后续可改：

- App：`app.proxyapp.client`
- Tunnel：`app.proxyapp.client.tunnel`
- App Group：`group.app.proxyapp.client`

脚本任务进入独立串行队列，同一时间只执行一个。任务可取消；取消或失败不影响隧道主循环。第一版脚本语言为 JavaScript，由 JavaScriptCore 执行。脚本可发起 HTTP 请求，请求结束后回调；取消任务时中止尚未完成的请求。

## 6. 界面

主程序底部四个页：

1. **连接**：开关、当前节点、当前配置名、最近错误。
2. **节点**：列表、手动添加、导入分享链接、按延迟或权重排序。
3. **配置**：编辑 `[Settings]`、`[Routing]`、`[Hosts]`、`[Rewrites]`。
4. **更多**：订阅、脚本、日志、关于。

小组件、Today、快捷指令只做控制面：查看状态、开关隧道、更新订阅。它们不转发流量。

界面语言第一版使用简体中文。

## 7. 配置与节点

用户配置文件沿用文档中的四段：

- `[Settings]`：`bypass-system-proxy`、`skip-proxy`、`dns-server`、`fallback-dns-server`、`ipv6`、`prefer-ipv6`、`udp-unsupported-behaviour`
- `[Routing]`：`类型,参数,策略[,no-resolve]`，按顺序首匹配；策略为 `DIRECT`、`PROXY`、`REJECT`；支持 `AND` / `OR`
- `[Hosts]`：`主机=地址`
- `[Rewrites]`：正则、目标 URL、可选状态码；第一版只保存

规则类型第一版固定为：`DOMAIN-SUFFIX`、`DOMAIN`、`DOMAIN-KEYWORD`、`IP-CIDR`、`GEOIP`、`FINAL`。未命中任何规则时走 `FINAL`；若配置没有 `FINAL`，默认 `PROXY`。

`GEOIP` 第一版在 `ProxyCore` 里只校验国家代码是否为两个字母；主程序预览不解析 IP 归属。隧道运行时把 `GEOIP` 规则交给 Libbox。若某条 `GEOIP` 规则缺少国家代码，保存时拒绝该配置。

节点单独存在 `nodes.json`，不写进 INI。每个节点至少包含：`id`、`name`、`protocol`、`host`、`port`、协议专用字段、`weight`、最近一次延迟。当前选中节点的 `id` 存在共享状态里。`PROXY` 策略把流量交给当前选中节点。

分享链接只作为导入格式，支持这些 scheme：`http`、`socks`、`socks5`、`ss`、`vmess`、`trojan`、`vless`、`hysteria2`、`hy2`。导入后转成本产品节点模型。

订阅拉取远程文本。文本可以是本产品 INI，或每行一条分享链接。校验失败则不覆盖现有配置。主程序用 `BGTaskScheduler` 做后台拉取，后台任务只更新共享文件，不启动或停止隧道。

## 8. 共享文件

App Group 容器内固定这些路径：

- `current.conf`：当前 INI 配置
- `nodes.json`：节点列表和当前选中节点
- `subscriptions.json`：订阅 URL、上次成功时间、上次错误
- `runtime.json`：连接状态、最近错误、当前节点名
- `scripts/`：脚本文件

主程序是这些文件的唯一写入方。扩展只读配置和节点，并把运行状态写回 `runtime.json`。

## 9. 配置编译

`ProxyCore` 提供单向编译：本产品配置 + 当前节点 → sing-box JSON。

映射原则：

- `[Settings]` 映射到 DNS、IPv6、绕过地址
- `[Hosts]` 映射到 DNS 静态记录
- `[Routing]` 映射到 route rules，保持首匹配顺序
- 当前节点映射到对应 outbound
- `[Rewrites]` 不进入第一版的运行配置

编译失败时不启动核心，并把错误写入 `runtime.json`。

## 10. 错误处理

- 配置缺段、规则语法错误、未知策略：拒绝保存，并指出行号。
- 订阅下载失败，或内容既不是合法 INI 也不是合法分享链接列表：保留旧配置，界面显示原因。
- 模拟器上启动隧道失败：连接页显示“当前环境不能建立 Packet Tunnel”。
- Libbox 启动失败：扩展把错误写入 `runtime.json`，主程序展示。
- 脚本超时或抛错：只让该次任务失败。

## 11. 测试与第一版验收

在这台 Mac 上以模拟器为主：

- `xcodebuild` 能编过主程序和全部扩展。
- 模拟器能打开四个主页面，完成节点增删、配置编辑、订阅保存。
- 单元测试覆盖：INI 解析、规则首匹配、`AND` / `OR`、Hosts、订阅校验、分享链接导入、INI 到 sing-box 的编译。
- `[Rewrites]` 能解析，执行路径保持关闭。
- Packet Tunnel 能编译；模拟器上允许启动失败，但错误要可见。

单元测试放在 `ProxyCore`，不依赖真机 VPN。

## 12. 实现顺序

1. 建立 Xcode 工程、`ProxyCore` 和共享容器读写。
2. 完成配置解析、规则预览、节点模型和单元测试。
3. 完成主程序四个页面、订阅和脚本队列。
4. 加入 Packet Tunnel 骨架、配置编译和 Libbox 接入点。Libbox 以预编译 `Libbox.xcframework` 形式接入；若构建机还没有该框架，隧道 target 仍须能编译，启动时返回“核心未接入”并写入 `runtime.json`。
5. 补齐 Widget、Today、Intents、Shortcuts。
6. 模拟器验收和编译验收。

真机隧道连通不在第一版验收范围内。
