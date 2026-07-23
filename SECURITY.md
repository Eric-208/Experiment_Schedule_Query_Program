# Security Policy

## Supported Versions

| Version | Supported          |
| ------- | ------------------ |
| 1.0.x   | :white_check_mark: |

## Reporting a Vulnerability

如果你发现安全漏洞，请通过仓库维护者的私有渠道报告（如 GitHub Security Advisories 或维护者邮箱），并尽量提供：

- 漏洞描述与影响范围
- 复现步骤
- 受影响的版本
- 可能的修复建议（如有）

维护者会在合理时间内确认收到，并在修复后发布更新。

## 已知注意事项

- 本程序为本地 CLI 工具，不联网、不收集用户数据。
- `data/students.txt` 中的姓名由使用者自行维护；请勿在公开仓库中提交真实个人信息。
- 怀旧开源版附带的 `data/students.txt` 已使用化名（`同学1` … `同学27`）；组号与排班关系来自原课程数据，但姓名已脱敏。
- HTML 导出文件写入程序运行目录，请从可信来源获取程序与数据文件。
