# 02 · 配置格式（default.conf）

证据：`re/extracted/Payload/ProxyApp.app/default.conf`（702 行，版本自带默认配置）+ 二进制 `strings` 交叉验证（规则关键字出现在 `ProxyApp` / `PacketTunnel` 中）。

## 节结构

```
[General]   # 行 1–33：全局行为
[Rule]      # 行 34–696：614 条规则（见下）
[Host]      # 行 697–699：本地 hosts 映射
[URL Rewrite] # 行 700–702：正则 URL 重写
```

## [General] 关键键（默认值）

| 键 | 默认 | 含义（以注释原文为准） |
|---|---|---|
| `bypass-system` | `true` | 绕过系统代理设置 |
| `skip-proxy` | 私网网段 + `localhost, *.local, captive.apple.com` | 不走代理的地址 |
| `tun-excluded-routes` | 私网/保留网段 CIDR 列表 | TUN 排除路由 |
| `dns-server` / `fallback-dns-server` | `system` | 主/备用 DNS |
| `ipv6` / `prefer-ipv6` | `true` / `false` | IPv6 支持与偏好 |
| `icmp-auto-reply` | `true` | 自动回复 ICMP |
| `private-ip-answer` | `true` | DNS 返回私网 IP 时视为劫持并强制代理 |
| `udp-policy-not-supported-behaviour` | `REJECT` | UDP 匹配不支持 UDP 中继的策略时：`DIRECT` 或 `REJECT` |

其余键见 `default.conf` 行 1–33 的逐行注释（`dns-direct-system`、`always-reject-url-rewrite`、`dns-direct-fallback-proxy`、`use-local-host-item-for-proxy` 等）。

## [Rule] 规则统计（已执行 `sed` 计数）

- `DOMAIN-SUFFIX`：560 条（主导）
- `IP-CIDR`：23 条；`DOMAIN`：19；`DOMAIN-KEYWORD`：10；`GEOIP`：1（`GEOIP,CN,DIRECT`）；`FINAL`：1（`FINAL,PROXY`）
- 语法：`TYPE,参数,策略[,no-resolve]`，策略如 `DIRECT` / `PROXY` / `REJECT` / `REJECT-NO-DROP`。
- 支持逻辑组合：`AND,((PROTOCOL,UDP),(DEST-PORT,443)),REJECT-NO-DROP`（注释示例，行 37–38，屏蔽 HTTP3/QUIC）。
- 规则按顺序首匹配（推断：`FINAL` 置于末尾；未反编译规则引擎确认，见 `04-findings.md`）。

## [Host] / [URL Rewrite]

- `[Host]`：`localhost=127.0.0.1`（本地映射，配合 `use-local-host-item-for-proxy`）。
- `[URL Rewrite]`：正则 → 目标 URL + 状态码，如 `^https?://(www.)?g.cn($|/.*) https://www.google.com$2 302`。

## 订阅与后台任务（已验证）

`Info.plist` 的 `BGTaskSchedulerPermittedIdentifiers`：

- `com.exampleauthor.ProxyApp.subscribe`（订阅更新）
- `com.exampleauthor.ProxyApp.config`（注：原文为 `com.exampleauthor.ProxyApp.config`）
- `com.exampleauthor.ProxyApp.module`（模块更新）
- 第 4 个标识见 `re/inventory/extracted__Payload__ProxyApp.app__Info.plist.json`。

`UIBackgroundModes` 仅 `processing`。订阅 URL 判定见反编译：`-[NSString(HTTPHeader) isSubscribeURL]`（`re/decompiled/ProxyApp/0x*_isSubscribeURL_*.c`）。
