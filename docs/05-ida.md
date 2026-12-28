# 05 · IDA Pro 9.4 说明

## 本机状态（已实测）

- 程序：`/Users/George/ida-pro-9.4/IDA Professional 9.4.app/Contents/MacOS/ida`
- 许可证：`~/.idapro/idapro.hexlic`（MD5 `bde0a6266dfb273ef714fd0de9379fe6`，与 `re/idapro-9.4.hexlic` 相同）
- 实测：`ida -A -B <Mach-O>` 退出码 `0`，生成 `.i64`，日志显示 `License: 14-0000-FFFF-88 (1 user)`。

仓库中删除 `re/idapro-9.4.hexlic` / `re/keygen*` 不影响本机（本机用的是 `~/.idapro/` 下的副本）。

## 文件作用

| 文件 | 作用 |
|---|---|
| `idapro-9.4.hexlic` | IDA Pro 9.4 许可证（到期 2033-12-31，含 HEXARM64 等 add-on） |
| `keygen-9.4.js` | Node.js 脚本：生成 `idapro-9.4.hexlic`，并就地补丁 `libida.dylib` 等 |
| `keygen3.py` | Python 脚本：生成 `idapro.hexlic`，并生成 `libida*.dylib` 补丁版（需手动替换） |
| `ida-mcp.json` | REA agent 的 MCP 配置（`ida-mcp stdio --agent=rea`），IDA 本体不依赖 |

## 生成环境

- `keygen-9.4.js`：Node.js（本机 `v24.24.0`），仅内置 `fs` / `crypto`，在 IDA 安装目录下运行。
- `keygen3.py`：Python 3（本机 `3.15.2`），仅标准库 `json` / `hashlib` / `os`。

## 存档（不在任何 Git 仓库内）

```
~/AICoding/archive/ida-9.4/
├── idapro-9.4.hexlic   MD5 bde0a6266dfb273ef714fd0de9379fe6
├── keygen-9.4.js       MD5 e81ece9b18d4ce4ae2a4ef41fc3ddf12
└── keygen3.py          MD5 36a8aae7da9e774f6523286b2c963a89
```

恢复许可证：`cp ~/AICoding/archive/ida-9.4/idapro-9.4.hexlic ~/.idapro/idapro.hexlic`；彻底重来则用 Node 跑 `keygen-9.4.js`。
