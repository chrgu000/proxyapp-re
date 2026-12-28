# 配置格式（原创规格）

INI 风格文本，分四个部分。键名与示例均为本规格原创，可按需调整。

## [Settings]

| 键 | 含义 |
|---|---|
| `bypass-system-proxy` | 是否绕过系统代理设置 |
| `skip-proxy` | 不走代理的地址列表（如私网网段、localhost） |
| `dns-server` / `fallback-dns-server` | 主/备用 DNS，默认跟随系统 |
| `ipv6` / `prefer-ipv6` | 是否启用 IPv6、是否优先 IPv6 |
| `udp-unsupported-behaviour` | UDP 命中不支持 UDP 中继的策略时：`DIRECT` 或 `REJECT` |

## [Routing]

规则语法：`类型,参数,策略[,no-resolve]`，按顺序首匹配。

- 类型：域名后缀、精确域名、域名关键字、IP 网段、地区、兜底。
- 策略：`DIRECT`（直连）、`PROXY`（经代理）、`REJECT`（拒绝）。
- 支持逻辑组合：多个条件用 `AND` / `OR` 连接，如屏蔽特定协议与端口组合。

## [Hosts]

本地主机映射，如 `localhost=127.0.0.1`，DNS 查询优先命中。

## [Rewrites]

正则 URL 重写：匹配源 URL 后替换为目标 URL，并可指定状态码（如 302）。

## 订阅

主程序定期拉取远程配置文本，校验后写入共享容器供隧道扩展使用；后台任务仅用于拉取，不参与转发。
