# FlyBird · 桌面飞鸟

> 华中科技大学 网络空间安全学院 ·《软件工程与项目管理》课程项目

基于 **Qt 6 Widgets（C++11 / qmake）** 的 Flappy Bird 风格桌面小游戏：按空格或鼠标左键让小鸟拍翅，穿过管道得分，用金币在商店购买护盾、缓降等道具，挑战本地排行榜。

![游戏进行中](screenshots/gameplay.png)

## ✨ 功能特性

- **五态状态机**：Init / Playing / Paused / GameOver / Shop，输入矩阵与面板覆盖层统一由 `Game::setState()` 管理
- **物理与手感**：固定 16 ms 步长、重力 1250 px/s²、拍翅 −500 px/s；小鸟三帧扇动动画
- **难度曲线**：每 3 分升一档 —— 上下管间隙 220 → 200 → 180 px，速度 250 → 300 → 350 px/s，水平间距 320 px，相邻上管高度差 ≤ 70 px
- **道具与商店**：护盾（8 金币，挡一次碰撞 + 0.5 s 无敌）、缓降（5 金币，3 秒**世界慢动作**，结束前小鸟闪 3 下）；库存上限 3
- **奖励球**：每通过 5 根管道出现，在小鸟高度附近生成，碰到随机获得一个道具
- **计分与金币**：过 1 根 +1 分；连过 5 根后每根 2 金币；0 分不入榜
- **排行榜**：本地 Top 10，显示与上一局比较的名次变化
- **存档**：`%APPDATA%\FlyBird\profile.json`（schemaVersion 2，字段级回退、旧档迁移、写档失败不崩溃）
- **本地化**：中文 / English 实时切换（`QTranslator`）
- **音频**：QSoundEffect 播放 3 个音效 + 2 首 BGM（0.3 s 淡入淡出）；没有音频设备时自动静音降级
- **高 DPI**：400×600 逻辑尺寸按设备像素比等比缩放
- **其他**：暂停、帮助（H）、设置（音量 / 静音 / 语言 / 起始难度）、“新纪录”提示

## 📸 截图

| 初始界面 | 商店 | 排行榜 |
|---|---|---|
| ![初始界面](screenshots/start.png) | ![商店](screenshots/shop.png) | ![排行榜](screenshots/rank.png) |

| 帮助 | 设置 | 游戏结束 |
|---|---|---|
| ![帮助](screenshots/help.png) | ![设置](screenshots/settings.png) | ![游戏结束](screenshots/gameover.png) |

## 🎮 下载与运行

### 安装向导版（推荐）

在 **[Releases 页面](https://github.com/theminder21/flybird/releases/tag/v1.0)** 下载 **[FlyBird_Setup_v1.0.exe](https://github.com/theminder21/flybird/releases/download/v1.0/FlyBird_Setup_v1.0.exe)**，双击运行安装向导：可选择安装目录，自动创建开始菜单（及可选桌面）快捷方式，也可在“设置 → 应用” / 控制面板中卸载。安装包内置全部 Qt 运行库，并在 `docs\FlyBird 软件使用说明书.pdf` 附上使用说明书（默认装到当前用户目录，无需管理员权限）。

### 免安装版

在 **[Releases 页面](https://github.com/theminder21/flybird/releases/tag/v1.0)** 下载 `FlyBird-v1.0-win64.zip`（[直接下载](https://github.com/theminder21/flybird/releases/download/v1.0/FlyBird-v1.0-win64.zip)），解压后双击 `flyBrid.exe` 即可运行（已自带 Qt 运行库，**无需安装 Qt**）。

- 首次运行若出现 Windows SmartScreen 提示：点击“更多信息 → 仍要运行”
- 存档位置：`%APPDATA%\FlyBird\profile.json`，删除该文件并重启即恢复初始状态
- 系统要求：Windows 10 / 11 x64

### 操作

| 按键 | 作用 |
|---|---|
| 空格 / 鼠标左键 | 开始游戏、拍翅、结束后重开 |
| P 或 Esc | 暂停 / 继续 |
| Esc | 返回上一层；初始界面按 Esc 退出 |
| S | 打开商店 |
| H | 打开帮助 |
| Shift | 使用缓降道具 |

## 🔧 构建

需要 Qt 6.12.1（MinGW 64-bit 工具链）或兼容的 Qt 6.x。

```bash
qmake flyBrid.pro
mingw32-make -j4
```

> 如果 `moc` 报 “Could not initialize license client”，这是 Qt 6.12 的 license 服务提示；
> 设置环境变量 `QTFRAMEWORK_BYPASS_LICENSE_CHECK=1` 后重新构建即可（常规 Qt 安装一般不会遇到）。

## 📁 项目结构

```
.
├─ flyBrid.pro           qmake 工程
├─ *.cpp / *.h           游戏源码
│   ├─ game.*            状态机 / 主循环 / 输入 / 业务编排
│   ├─ bird.* pipe.* pipespawner.* rewardball.* item.*   游戏实体
│   ├─ scoreboard.*      金币、道具、排行榜、设置与存档
│   ├─ audio.*           音效与 BGM（QSoundEffect）
│   └─ ui_*.cpp / ui_panels.h                            七个界面面板 + HUD
├─ assets/               图片与音频资源（qrc 打包）
├─ i18n/                 中英文翻译（.ts / .qm）
├─ docs/                 课程交付文档（PDF）
├─ screenshots/          程序截图
└─ README.md
```

## 📚 文档

| 文档 | 文件 |
|---|---|
| 项目工作总结报告 | [docs/01_项目工作总结报告.pdf](docs/01_项目工作总结报告.pdf) |
| 项目角色分配表 | [docs/02_项目角色分配表.pdf](docs/02_项目角色分配表.pdf) |
| 需求规格说明书 | [docs/03_需求规格说明书.pdf](docs/03_需求规格说明书.pdf) |
| 面向对象分析报告（OOA） | [docs/04_面向对象分析报告.pdf](docs/04_面向对象分析报告.pdf) |
| 面向对象设计报告（OOD） | [docs/05_面向对象设计报告.pdf](docs/05_面向对象设计报告.pdf) |
| 测试工作总结报告 | [docs/06_测试工作总结报告.pdf](docs/06_测试工作总结报告.pdf) |
| 软件使用说明书（安装手册 · 使用手册 · FAQ） | [docs/07_软件使用说明书.pdf](docs/07_软件使用说明书.pdf) |

## 👥 团队分工

| 岗位 | 姓名 | 核心职责 |
|---|---|---|
| 项目经理 | 李一叮 | 计划与进度、集成合并、发布打包、文档与答辩 |
| OOP 架构师 | 刘海岳 | OOAD、接口冻结、Game 状态机与主循环、存档与排行榜 |
| 桌面开发 A | 刘中瑞 | 小鸟、管道、生成与难度、道具与奖励球、音频 |
| 桌面开发 B | 徐宇拓 | 界面面板与 HUD、中英文本地化 |
| 资源设计师 | 杨城龙 | 图标与面板素材、音效与 BGM、qrc 资源清单 |
| 测试工程师 | 白瑞熙 | 测试用例、自动化脚本、功能/性能/稳定性测试 |

## 🗓 版本

- **v1.0**（2026-12-24）最终发布版：缓降改为慢动作、难度优化、音频修复、新纪录提示、鼠标操作修复等
- v0.1 → v0.7：基线修复 → 可玩闭环 → 界面与本地化 → 测试与缺陷修复

## 📄 许可

[MIT License](LICENSE)

本项目为课程教学用途。
