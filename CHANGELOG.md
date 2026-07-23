# Changelog

本文件记录 ESQP 怀旧开源版的主要变更。

格式基于 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)。

## [1.0.0] - 2026-07-23

### Added

- **怀旧开源版**首次发布：MIT 许可证、中英双语 README、CONTRIBUTING、CI 构建。
- 数据外置至 `data/` 目录，支持自动识别学生/组数/实验数量。
- 命令行选项：`--help`、`--version`、`--data-dir`。
- 自动从可执行文件所在目录定位 `data/` 文件夹。
- HTML 导出时对实验名称进行转义。
- 单元测试（`esqp_tests`）、冒烟测试脚本、发布前检查脚本与 CI 集成。
- 发布打包脚本 `scripts/package.ps1`。

### Changed

- 由 [projects](https://github.com/Eric-208/projects) 解决方案中的 `search_schedule` 子项目重构为独立单项目仓库 **ESQP**。
- 数据加载由硬编码改为运行时从文件读取；示例学生姓名改为化名（`同学1` … `同学27`）。
- 合并控制台输出与 HTML 导出的排班逻辑，减少不一致风险。
- Windows 控制台启用 UTF-8 与虚拟终端（ANSI 颜色）。

### Fixed

- Linux 编译兼容性（`malloc.h` → `stdlib.h`）。
- 全角数字（`０`–`９`）转半角的 UTF-8 解析。
- HTML 导出中途失败时的文件句柄泄漏与残缺文件残留。
- 若干编译器警告与英文错误信息表述。

[1.0.0]: https://github.com/Eric-208/ESQP/releases/tag/v1.0.0
