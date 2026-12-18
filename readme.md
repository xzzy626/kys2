# kys2（my_kys-cpp）

> **本项目是基于开源项目 [scarsty/kys-cpp](https://github.com/scarsty/kys-cpp) 进行改造的项目。**
>
> 上游 `kys-cpp` 是基于 SDL2 的《金庸群侠传》C++ 复刻框架；本项目在其代码与框架基础上进行二次开发，
> **实现（复刻）了网上由「半瓶神仙醋」发行的 Flash 游戏《金庸群侠传2》** —— 包括标题/建角/大地图/子场景流程、
> 金庸群侠传2 的 Lua 事件脚本体系、气槽格挡式战斗系统、武功/内功/装备/物品/商店/存档 UI，以及基于 SQLite 的 KYS2 存档。

<img src='pic/1.png' />

## 与上游项目的关系

| 项目 | 说明 |
| --- | --- |
| 上游开源项目 | [scarsty/kys-cpp](https://github.com/scarsty/kys-cpp)（另见 [Gitee 镜像](https://gitee.com/scarsty/kys-cpp)）：以 SDL2 为基础实现的 2D 游戏框架，也是 DOS 游戏《金庸群侠传》的 C++ 移植范例 |
| 本项目 | `my_kys-cpp` / `kys2`：在 `kys-cpp` 之上改造，面向「半瓶神仙醋」版《金庸群侠传2》的实现 |
| 游戏原作 | 《金庸群侠传2》（Flash 网页游戏），由「半瓶神仙醋」于网上发行；本项目是对该作的同人复刻实现，仅供学习交流，**禁止任何形式的商业用途** |

上游 `kys-cpp` 的原有功能（DOS 版《金庸群侠传》的复刻内容、框架组件等）大多保留在本工程中；本项目的核心新增内容是 **KYS2 层**。

## 本项目实现的内容

在保留上游引擎（`RunNode`、`Scene`、`Engine`、`TextureManager`、`Font`、`Audio`、`Save`/`NewSave` 等）的前提下，新增了约 90 个 `src/KYS2*` 源文件（约 1.17 万行），实现了《金庸群侠传2》的主要玩法：

- **场景流程**：标题画面（动画、新游戏/读档/介绍/退出）→ 随机建角（属性随机、姓名输入）→ 大地图（9 个地点按钮）→ 子场景（按数据动态生成按钮、挂载状态栏 UI）→ 战斗结算。
- **事件系统**：`KYS2Event` + `KYS2Script`，支持 Lua 事件脚本（`instruct_XX` 指令绑定）与二进制模式；`work/game/script/oldKYS2event/` 下为对应的事件脚本。
- **战斗系统**：`KYS2BattleScene` 主战斗（血条/内力条、气槽、招式栏、道具栏、敌人/玩家动画状态机、胜负判定）、`KYS2BattleSceneIns` 战斗教学层、`KYS2BattleSceneTBG` 演出型战斗，以及武功特效、伤害飘字等。
- **角色与面板 UI**：属性、武功（拳/掌/指/剑/内）、物品（装备/丹药/剧情）、内功、存档/读档、退出确认、重开结算，以及对话气泡、选项菜单、提示框、商店界面、文本输入框等控件。
- **数据与存档**：`KYS2_Role`、`KYS2_Item`、`KYS2_SubMapInfo`、`KYS2_Shop`、`KYS2_Neigong`、`KYS2_Head` 等数据结构，支持 SQLite 存档（`NewSave` 字段映射）及 `game_data.h` 中的默认数据。

> 说明：KYS2 系统已打通新游戏、建角、主场景、子场景、事件脚本、战斗、存读档等主链路；当前工程主要接入了部分战斗/招式资源，其余武功、道具、内功等内容尚待继续铺开。

## 仓库说明（子模块无需提交）

- 上游仓库包含一个 git 子模块 [`mlcc`](https://github.com/scarsty/mlcc)（`kys-cpp` 的公共基础库，如配置读取、字符转换、日志等）。
- **子模块内容不随本仓库提交**（`.gitignore` 已忽略 `mlcc/`），本仓库只提交主工程自身的代码与资源。
- 克隆本仓库后，请自行获取 `mlcc` 并放到根目录的 `mlcc/` 下，例如：

```bash
git clone https://github.com/scarsty/mlcc.git mlcc
```

- 运行游戏还需要 `work/game/` 下的游戏资源（脚本、图库、字体、音乐、初始存档等，`work/` 亦不随仓库提交）。资源文件可从上游发布页或按 `doc/` 中的说明准备；没有资源时程序无法正常进入游戏。

## 如何编译

### 依赖（Windows 推荐 vcpkg）

```bat
.\vcpkg install sdl2:x64-windows sdl2-image:x64-windows sdl2-ttf:x64-windows sdl2-mixer:x64-windows lua:x64-windows opencc:x64-windows sqlite3:x64-windows libiconv:x64-windows asio:x64-windows picosha2:x64-windows yaml-cpp:x64-windows libzip:x64-windows
.\vcpkg.exe integrate install
```

### 编译步骤

1. 按上一节把子模块 `mlcc` 克隆到根目录 `mlcc/`。
2. 使用 Visual Studio（建议 VS2022，X64 平台）打开 `kys2.sln`，直接编译即可。解决方案中包含主工程 `src/kys.vcxproj`（生成 `kys.exe`）和辅助工具工程 `abc`。
3. 将编译产物与 `work/game/` 资源放在合适的相对位置后运行（详见上游 `doc/` 目录与 `src/Application.cpp` 中的资源路径配置）。

Linux 下编译可参考 `doc/` 目录中的文档（不含联机对战部分）；依赖的详细解释见 `doc/dependencies.md`。
如需播放视频过场（如开场动画），需先编译 [smallpot](https://github.com/scarsty/smallpot) 动态库，默认不开启（`WITH_SMALLPOT`）。

## 文档

除上游 `doc/` 下的说明（`dependencies.md`、`introduction.md`、`how-to-build-ubuntu.zh.md`、`introduction-hades.md`）外，本仓库还包含针对当前改造代码的两份分析文档：

- [`kys2_new.md`](kys2_new.md)：`my_kys-cpp` 中 KYS2 新代码架构详解 —— 场景层、事件层、数据层、UI 层、战斗层、代码风险与扩展方法。
- [`cplus.md`](cplus.md)（PDF 版：[`cplus.pdf`](cplus.pdf)）：工程中用到的高级 C++ 语法与技巧详解。

## 运行截图

<img src='pic/1.png' />
<img src='pic/2.png' />
<img src='pic/3.png' />

## 授权

本项目沿用上游 [scarsty/kys-cpp](https://github.com/scarsty/kys-cpp) 的授权方式（见 [`LICENSE`](LICENSE)），以下文本中文与英文冲突时以中文为准：

```
以 BSD 3-Clause License 授权发布，但是包含两个附加条款：
一般情况下，可以自由使用代码，也可自由用于商业情况。
但若将其用于金庸武侠题材的游戏，则严禁任何形式的牟利行为。

The source codes are distributed under BSD 3-Clause License license, with two additional clauses.
Full right of the codes is granted.
If the codes are used in Jin Yong's novels related games, the game is strictly prohibited for profit.
```

《金庸群侠传2》原作及相关美术、剧情、名称等知识产权归原作者「半瓶神仙醋」及相应权利人所有；本仓库仅为个人学习、研究与技术交流用途的非营利同人实现。

## 致谢

- 感谢 [scarsty/kys-cpp](https://github.com/scarsty/kys-cpp) 作者及所有贡献者提供的开源框架与复刻范例。
- 感谢「半瓶神仙醋」创作并发行《金庸群侠传2》。
- 感谢上游 `doc/` 中列出的各开源依赖项目，以及上游 `readme.md` 中致谢的各位朋友。
- 纪念金庸先生对武侠文化的贡献。
