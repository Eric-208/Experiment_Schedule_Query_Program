# ESQP — 实验安排查询程序

**Experiment Schedule Query Program (ESQP)**

版本：1.0.0（怀旧开源版） | Version: 1.0.0 (Nostalgia Open Source Edition)

[English](#english) · [中文](#%E4%B8%AD%E6%96%87)

---

## 中文

### 项目简介

本程序帮助大学物理实验（光学）课程的同学按姓名或组号查询实验排班，并支持导出 HTML 纪念册。

**怀旧开源版**在保留原程序排班逻辑与界面文案风格的同时，将数据外置、补充自动化测试与 CI，并以 MIT 协议公开发布。

### 项目渊源

本仓库 **ESQP** 由个人解决方案仓库 [projects](https://github.com/Eric-208/projects) 演化而来：该解决方案中唯一的子项目为 `search_schedule`（实验排班查询）。复制并重构后，ESQP 成为**独立的单项目仓库**（不再使用 solutions + 子项目的结构）。

> **命名说明：** 项目正确缩写为 **ESQP**（Experiment Schedule Query Program）。若本地文件夹仍名为 `EQSP`，请重命名为 `ESQP` 以免混淆。

示例数据中的学生姓名（如「同学1」「同学2」）均为**化名**，与任何真实个人无关。如需实际使用，请编辑 `data/students.txt`。

### 许可证

本项目采用 [MIT License](LICENSE) 开源。

### 数据文件

程序启动时从 `data/` 目录读取以下文件（行数由程序自动识别，无需修改源代码中的数量宏）：

| 文件 | 格式 |
|------|------|
| `experiments.txt` | 每行：`实验名称\|周数`（各实验周数之和即为排班总周数） |
| `students.txt` | 每行：`姓名\|组号` |
| `schedule.txt` | 每行一组，每组的实验安排表序号（空格分隔，数量须与排班总周数一致） |
| `holidays.txt` | 每行：`假期名称\|周次索引（从 0 开始）` |

**说明：** 早期版本将上述数据硬编码在源代码中，以便同学只需双击 exe 即可使用。开源版改为外部文件，便于修改与维护。

程序会**自动在可执行文件所在目录**查找 `data/` 文件夹，因此双击 exe 即可运行，无需手动设置工作目录。也可通过 `--data-dir` 指定自定义数据目录。

### 编译与运行

#### 方式一：Visual Studio（推荐，Windows）

1. 用 Visual Studio 2022 或更新版本打开 `esqp.slnx`（或打开文件夹后选择 CMake 预设 `vs2026` / `vs2022` / `default`）。
2. 选择 `x64` + `Release` 配置，编译并运行（F5）。
3. 工程已配置**后期生成事件**，编译后会自动将 `data/` 复制到输出目录（如 `x64/Release/`）。

也可在项目根目录运行（脚本会自动尝试 `vs2026` → `vs2022` → 本机最新 VS 生成器）：

```powershell
.\scripts\build.ps1
# 或指定预设：$env:ESQP_CMAKE_PRESET = "vs2026"; .\scripts\build.ps1
```

#### 方式二：CMake（Windows / Linux / macOS）

```bash
cmake --preset default
cmake --build --preset default
```

或使用脚本：

```bash
# Windows (PowerShell)
.\scripts\build.ps1

# Linux / macOS
./scripts/build.sh
```

构建完成后，`data/` 会自动复制到可执行文件所在目录。运行：

```bash
# Windows (MSVC 多配置)
build\Release\esqp.exe

# Windows (单配置) / Linux / macOS
build\esqp.exe
# 或
./build/esqp
```

### 命令行选项

```bash
esqp --help              # 显示帮助
esqp --version           # 显示版本号
esqp --data-dir <目录>   # 指定数据目录（含 experiments.txt 等文件）
```

### 使用方法

1. 启动程序。
2. 按提示操作：
   - 输入组号，查询该组实验排班；
   - 输入学生姓名（支持首尾空格自动去除），查询该生所属组；
   - 姓名不确定时，可输入片段（允许最多 2 个字的编辑距离），程序会模糊匹配；
   - 输入全角数字组号（如 `１０`）也可识别；
   - 输入 `0` 倒计时退出；
   - 直接回车查看免责声明与结课寄语。
3. 查询成功后可输入 `Y`/`y` 导出 HTML 文件（`ESQP_Memory_Album_Group_N.html`）。

### 平台说明

- **Windows**：完整支持，含控制台 UTF-8 显示与 ANSI 颜色。
- **Linux / macOS**：可通过 CMake 编译运行；控制台中文显示效果因终端而异。

### 测试

```powershell
# 编译 + 单元测试 + 冒烟测试（推荐）
.\scripts\build.ps1

# 仅运行冒烟测试
.\scripts\smoke_test.ps1
```

```bash
cmake --preset default && cmake --build --preset default
ctest --test-dir build --output-on-failure
./scripts/smoke_test.sh build/esqp
```

### 发布打包

```powershell
.\scripts\build.ps1
.\scripts\package.ps1
# 输出：dist\ESQP-1.0.0-win64.zip
```

发布前若需清除旧 Git 历史，可在本地创建孤儿分支后重新提交。也可运行发布前检查：

```powershell
.\scripts\pre_release_check.ps1
```

### 贡献

欢迎提交 Issue 与 Pull Request，详见 [CONTRIBUTING.md](CONTRIBUTING.md)。

### 免责声明

本程序以及其中与学生或实验等相关的所有信息，均仅供实验安排查询学习使用，请勿用于商业用途或非法活动。若程序显示与官方实验安排表有出入，以实验安排表为准。

---

## English

### Overview

ESQP helps students in university optics lab courses look up experiment schedules by name or group number, and export an HTML memory album.

The **Nostalgia Open Source Edition** keeps the original scheduling logic and nostalgic UI copy, while externalizing data files, adding automated tests and CI, and releasing under the MIT License.

### Project history

**ESQP** evolved from the personal solution repo [projects](https://github.com/Eric-208/projects), whose only project was `search_schedule`. ESQP is now a **standalone single-project repository** (not a solution with sub-projects).

> **Naming:** The correct acronym is **ESQP**. If your local folder is still named `EQSP`, rename it to `ESQP`.

Sample names in the bundled data (e.g. `同学1`, `同学2`) are **fictitious**. Replace `data/students.txt` with your own data for real use.

### License

Released under the [MIT License](LICENSE).

### Data files

At startup the program reads these files from a `data/` directory (row counts are detected automatically; no source-code constants to update):

| File | Format |
|------|--------|
| `experiments.txt` | One per line: `experiment name\|weeks` (sum of weeks = total schedule slots) |
| `students.txt` | One per line: `name\|group number` |
| `schedule.txt` | One line per group; space-separated schedule indices (count must match total weeks) |
| `holidays.txt` | One per line: `holiday name\|week index` (0-based) |

The program **automatically looks for `data/` next to the executable**, so double-clicking the binary works without setting a working directory. Use `--data-dir` to point to a custom folder.

### Build and run

#### Option 1: Visual Studio (Windows, recommended)

1. Open `esqp.slnx` in Visual Studio 2022 or newer, or open the repo folder and load CMake preset `vs2026`, `vs2022`, or `default`.
2. Build **x64 | Release** and run (F5).
3. A post-build step copies `data/` into the output directory (e.g. `x64/Release/`).

```powershell
.\scripts\build.ps1
```

#### Option 2: CMake (Windows / Linux / macOS)

```bash
cmake --preset default
cmake --build --preset default
```

Or use `scripts/build.ps1` (Windows) / `scripts/build.sh` (Linux/macOS).

Run:

```bash
build/Release/esqp.exe    # MSVC multi-config
build/esqp.exe            # single-config generators
./build/esqp              # Linux / macOS
```

### Command-line options

```bash
esqp --help
esqp --version
esqp --data-dir <path>    # folder containing experiments.txt, etc.
```

### Usage

1. Start the program.
2. Follow the prompts: enter a group number or student name; fuzzy name matching (edit distance ≤ 2); full-width digits accepted; `0` to exit; Enter alone for the disclaimer.
3. After a successful lookup, type `Y` or `y` to export HTML (`ESQP_Memory_Album_Group_N.html`).

### Platforms

- **Windows**: Full support (UTF-8 console, ANSI colors).
- **Linux / macOS**: Builds via CMake; CJK display depends on the terminal.

### Testing

```powershell
.\scripts\build.ps1          # build + unit tests + smoke tests
.\scripts\smoke_test.ps1     # smoke tests only
```

```bash
cmake --preset default && cmake --build --preset default
ctest --test-dir build --output-on-failure
./scripts/smoke_test.sh build/esqp
```

### Release packaging

```powershell
.\scripts\build.ps1
.\scripts\package.ps1
# Output: dist\ESQP-1.0.0-win64.zip
```

To publish with a clean history, create an orphan branch locally and make a fresh initial commit before pushing. Run `.\scripts\pre_release_check.ps1` for a pre-release sanity check.

### Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

### Disclaimer

For educational schedule lookup only. Not for commercial or unlawful use. If output disagrees with the official timetable, the official timetable prevails.
