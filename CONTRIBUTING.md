# Contributing / 贡献指南

感谢你对 ESQP（怀旧开源版）的关注！Thank you for your interest in ESQP!

## How to contribute / 如何贡献

1. Fork the repository and create a branch. / Fork 本仓库并创建分支。
2. Match the existing code style (tabs, Allman braces, `// For ...` include comments). / 保持与现有代码风格一致。
3. Verify the build with Visual Studio or CMake. / 确保 Visual Studio 或 CMake 编译通过。
4. Open a pull request with a short description of your changes. / 提交 Pull Request 并简要说明改动。

## Code style / 代码风格

- Tab indentation (`main.c` keeps the original 4-space indent). / Tab 缩进（`main.c` 除外）。
- Allman brace style. / 花括号另起一行。
- `// For ...` comments on `#include` lines.
- Error messages: `[%s] Error: ...` with `__func__`. / 错误信息格式见现有代码。
- User-facing strings may be bilingual (Chinese + English) where appropriate.

## Data files / 数据文件

- Do not commit real student names; use placeholders. / 请勿提交真实姓名。
- Row counts are read at runtime — no header macros to update. / 无需修改数量宏。
- Ensure the sum of experiment weeks in `experiments.txt` matches the number of values per line in `schedule.txt`.

## Reporting issues / 问题反馈

Please include reproduction steps, OS, build method (Visual Studio / CMake), and `esqp --version` output.

请附上复现步骤、操作系统、编译方式，以及 `esqp --version` 的输出。
