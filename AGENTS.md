# 交接：ProxyApp 产品规格（原创实现）

本仓库只有抽象产品规格与参考伪代码，没有二进制、清单或脚本。实现时请用 Apple 公开 API 和原创代码，不要复刻任何现有 App 的界面、资源、类名或配置原文。

## 目标

- iOS 代理客户端：主程序负责界面、配置编辑与订阅更新。
- Packet Tunnel 扩展负责 VPN 隧道、DNS 解析、规则匹配与流量转发。
- 配置为 INI 风格文本，分为设置、路由规则、主机映射、URL 重写四部分（见 `docs/02-config-format.md`）。

## 伪代码

`pseudocode/` 按模块存放参考伪代码（App / Tunnel / Intents / Today / Shortcuts），仅供理解行为参考，实现时请重写为原创代码。
