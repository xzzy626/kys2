# my_kys-cpp 中 KYS2 新代码架构详解

> 分析范围：`src/KYS2*.h`、`src/KYS2*.cpp`，以及它们依赖的 `Types.h`、`Save.h/.cpp`、`NewSave.h/.cpp`、`game_data.h`、`RunNode.h/.cpp`、`Scene.h/.cpp`。
>
> 文件规模：46 个 `KYS2*.h` + 46 个 `KYS2*.cpp`，共 92 个文件、约 1.17 万行。
>
> 重要事实：原版 `kys-cpp` 仓库中没有任何 KYS2 文件，因此这一批代码是你在本工程中新增的 KYS2 重写/扩展层，而不是从上游继承的旧代码。它复用了底层的 `RunNode`、`Scene`、`Engine`、`TextureManager`、`Font`、`Save`、`NewSave`，但场景、事件、战斗、UI 的组织方式都是新的。
>
> 运行验证：新游戏、存档/读档、主场景、子场景、事件脚本、战斗系统已经实际跑通；`work/game/script/oldKYS2event/oldevent_0.lua` ~ `oldevent_65.lua` 是作者新写的事件脚本，也能正常运行。**战斗系统本身已经完成**，当前只接入了一场战斗/一套招式资源，其他招式、道具、内功属于“内容资源尚未铺开”，不是“系统未实现”。因此本文不是纯静态推测，主链路有运行结果支撑；文中标注为风险的部分需要按“未覆盖分支或潜在问题”来理解。

---

## 目录

1. [一句话概括](#1-一句话概括)
2. [KYS2 在工程中的位置](#2-kys2-在工程中的位置)
3. [文件清单与职责划分](#3-文件清单与职责划分)
4. [总体架构图](#4-总体架构图)
5. [启动与主流程](#5-启动与主流程)
6. [场景层：Title / Intro / RandomRole / Main / Sub](#6-场景层title--intro--randomrole--main--sub)
7. [事件层：KYS2Event + KYS2Script](#7-事件层kys2event--kys2script)
8. [数据层：KYS2_* 结构与 SQLite 存档](#8-数据层kys2_-结构与-sqlite-存档)
9. [UI 层：KYS2UI 与各功能面板](#9-ui-层kys2ui-与各功能面板)
10. [战斗层：三种战斗场景与状态机](#10-战斗层三种战斗场景与状态机)
11. [关键代码细节与设计手法](#11-关键代码细节与设计手法)
12. [代码风险与可改进点](#12-代码风险与可改进点)
13. [如何扩展 KYS2](#13-如何扩展-kys2)
14. [总结](#14-总结)

---

## 1. 一句话概括

KYS2 代码把游戏拆成了五条相对独立的线：

```text
场景线：Title → RandomRole / Load → Main → SubScene
事件线：KYS2Event（调度） + KYS2Script（Lua 绑定）
数据线：KYS2_* 结构 + Save/NewSave + SQLite
UI 线：KYS2UI（状态栏/页签） + 各功能面板 + 通用控件
战斗线：KYS2BattleSceneIns（教学） / KYS2BattleScene（主战斗） / KYS2BattleSceneTBG（演出）
```

它们共同建立在旧的 `RunNode` 场景树和 `Scene` 基类之上：

- 每个场景/面板/按钮都是 `RunNode` 的子节点；
- 主循环由 `RunNode::run()` 提供；
- 绘制、事件、进入/退出通过虚函数钩子分发；
- 顶层节点挂在 `RunNode::root_` 上；
- 数据通过 `Save::getInstance()` 访问，存档落到 `save/*.db`（SQLite）。

---

## 2. KYS2 在工程中的位置

### 2.1 与旧代码的关系

KYS2 没有替换掉旧引擎，而是 **在旧引擎之上加了一层“KYS2 内容层”**：

```text
┌──────────────────────────────────────────────┐
│ KYS2 场景 / 事件 / 战斗 / UI                  │  ← 新增代码
├──────────────────────────────────────────────┤
│ RunNode / Scene / Engine / TextureManager     │  ← 旧框架
│ Font / Audio / Save / NewSave / game_data     │
├──────────────────────────────────────────────┤
│ SDL2 / Lua / sqlite3 / asio / yaml-cpp        │  ← 第三方库
└──────────────────────────────────────────────┘
```

复用的旧组件：

| 旧组件 | KYS2 中的用途 |
|---|---|
| `RunNode` | 场景树、绘制/事件循环、子节点管理、`root_` |
| `Scene` | 场景基类（带 `lightScene` / `darkScene` / `rest_time_` 等） |
| `Engine` | 窗口、渲染、事件轮询、文本输入 |
| `TextureManager` | 按 `"组名", id` 取纹理 |
| `Font` | 文字绘制、自动换行 |
| `Save` / `NewSave` | KYS2 数据的加载、保存、SQLite 表映射 |
| `game_data.h` | 大量硬编码的坐标、控件 id、场景按钮定义 |

### 2.2 KYS2 自己的边界

KYS2 新增的东西主要集中在：

- **新的数据结构**：`KYS2_Role`、`KYS2_Item`、`KYS2_SubMapInfo`、`KYS2_Shop`、`KYS2_Neigong`、`KYS2_Head`；
- **新的场景流**：标题 → 建角 → 大地图 → 子场景；
- **新的事件系统**：Lua 脚本 + `instruct_XX` 绑定；
- **新的战斗系统**：气槽、招式栏、道具栏、敌人/角色动画状态机；
- **新的 UI**：状态栏、属性/武功/物品/内功/存档/退出面板。

---

## 3. 文件清单与职责划分

### 3.1 场景与流程

| 文件 | 职责 |
|---|---|
| `KYS2TittleScene` | 标题画面、动画、四个入口按钮（新游戏/读档/介绍/退出） |
| `KYS2IntrodScene` | 游戏介绍页，一个“离开”按钮 |
| `KYS2RandomRoleScene` | 随机建角：属性随机、姓/名输入、确定/随机/选择按钮 |
| `KYS2MainScene` | 大地图：背景 + 9 个地点按钮 + 强制进入子场景/事件 |
| `KYS2SubScene` | 子场景：按 `KYS2_SubMapInfo` 动态生成按钮，挂载 `KYS2UI` |
| `KYS2AfterBattle` | 战斗胜利/失败结算图，点击退出 |

### 3.2 事件与脚本

| 文件 | 职责 |
|---|---|
| `KYS2Event` | 事件单例：持有对话框/菜单/提示/重开面板/绘制节点，负责 `callKYS2Event` |
| `KYS2Script` | Lua 单例：创建 `lua_State`，注册 `instruct_XX` 与字符串接口，执行脚本 |
| `KYS2EventMacro.h` | `instruct_00`、`instruct_71..103` 到 C++ 成员函数的别名宏 |

### 3.3 战斗

| 文件 | 职责 |
|---|---|
| `KYS2BattleSceneIns` | 战斗教学/说明层：10 页提示，点击翻页 |
| `KYS2BattleScene` | 主战斗系统：血条/内力条、气槽、招式/道具栏、敌人/玩家动画、胜负 |
| `KYS2BattleSceneTBG` | 演出型战斗：背景帧 + 角色帧的状态机，触发事件 65 |
| `KYS2Enemy` | 敌人/玩家角色的动画状态机（等待/普攻/发招/死亡） |
| `KYS2Effect` | 武功特效 + 武功名 + 伤害数字 |
| `KYS2Qicao` | 敌方气槽 |
| `KYS2RoleQicao` | 玩家气槽（分级更细） |
| `KYS2MagicSet` | 一类武功的横排按钮组 |
| `KYS2ItemSet` | 战斗道具横排按钮组 |
| `KYS2MagicButton` | 武功按钮基类（未学/受限/可用） |
| `KYS2MagicSelectButton` | 武功类别选择按钮 |
| `KYS2AttackButton` | 普通攻击按钮 |
| `KYS2ExitButton` | 逃跑按钮 |
| `KYS2ItemButton` | 战斗道具按钮 |
| `KYS2BattleShanhaiText` | 伤害数字飘字 |
| `KYS2MagicName` | 武功名称显示 |

### 3.4 UI 与控件

| 文件 | 职责 |
|---|---|
| `KYS2UI` | 子场景状态栏 + 六个页签（属性/武功/物品/内功/存档/退出） |
| `KYS2UIRoleProp` | 角色属性面板 |
| `KYS2UIMagic` | 武功面板（拳/掌/指/剑/内） |
| `KYS2UI_Item` | 物品面板容器（装备/丹药/剧情） |
| `KYS2UIEquip` | 装备面板 |
| `KYS2UIDan` | 丹药面板 |
| `KYS2UIPlot` | 剧情物品面板 |
| `KYS2UINeigong` | 内功面板 |
| `KYS2UISave` | 存档/读档面板 |
| `KYS2UICancel` | 退出确认面板 |
| `KYS2UIRestart` | 重开/结算演出面板 |
| `KYS2Button` | 通用图片按钮（继承 `TextBox`） |
| `KYS2MSButton` | 大地图地点按钮（画边框） |
| `KYS2SSButton` | 子场景按钮（可带头像、触发事件） |
| `KYS2TextBox` | 文本/图片控件基类 |
| `KYS2InputBox` | 文本输入框（UTF-8 输入、退格） |
| `KYS2Talk` | 对话气泡 |
| `KYS2TalkMenu` | 带选项的对话菜单 |
| `KYS2TalkMenuTip` | 带提示文字的对话菜单 |
| `KYS2Tip` | 通用提示框（确定/取消） |
| `KYS2DrawNode` | 通用图片/文字叠加与动画节点 |
| `KYS2Shop` | 商店界面 |

### 3.5 数据与常量

- `Types.h`：`KYS2_RoleSave`、`KYS2_ItemSave`、`KYS2_SubMapInfoSave`、`KYS2_NeigongSave`、`KYS2_HeadSave`、`KYS2_ShopSave` 等结构。
- `Save.h/.cpp`：`kys2_roles_mem_`、`kys2_roles_` 等内存容器和指针索引；`getKYS2Role()` 等访问器。
- `NewSave.h/.cpp`：把 KYS2 结构映射到 SQLite 表（`writeValues/readValues` + 字段偏移表）。
- `game_data.h`：大量坐标、按钮 id、`KYS2_SubMapInfo` 默认数据、`KYS2_Role` 默认角色等。

---

## 4. 总体架构图

```mermaid
flowchart TB
    subgraph Entry["入口与场景流"]
        Title["KYS2TittleScene<br/>标题"]
        Intro["KYS2IntrodScene<br/>介绍"]
        RandomRole["KYS2RandomRoleScene<br/>建角"]
        Main["KYS2MainScene<br/>大地图"]
        Sub["KYS2SubScene<br/>子场景"]
        After["KYS2AfterBattle<br/>战斗结算"]
    end

    subgraph Event["事件层"]
        KEvent["KYS2Event<br/>事件单例"]
        KScript["KYS2Script<br/>Lua 绑定"]
        Macro["KYS2EventMacro.h<br/>instruct_XX 别名"]
    end

    subgraph Battle["战斗层"]
        Ins["KYS2BattleSceneIns<br/>教学/说明"]
        BattleScene["KYS2BattleScene<br/>主战斗"]
        TBG["KYS2BattleSceneTBG<br/>演出战斗"]
        Enemy["KYS2Enemy"]
        Effect["KYS2Effect"]
        Qicao["KYS2Qicao / KYS2RoleQicao"]
        MagicSet["KYS2MagicSet"]
        ItemSet["KYS2ItemSet"]
    end

    subgraph UI["UI 层"]
        KUI["KYS2UI<br/>状态栏+页签"]
        Panels["属性/武功/物品/内功/存档/退出"]
        Widgets["Button / TextBox / Talk / Tip / DrawNode"]
    end

    subgraph Data["数据与底座"]
        Save["Save / NewSave<br/>SQLite"]
        Types["KYS2_* 结构"]
        RunNode["RunNode / Scene"]
        Engine["Engine / TextureManager / Font"]
    end

    Title --> RandomRole
    Title --> Intro
    Title --> KUI
    RandomRole --> Main
    Main --> Sub
    Sub --> KEvent
    KEvent --> KScript
    KEvent --> BattleScene
    KEvent --> TBG
    BattleScene --> Enemy
    BattleScene --> Effect
    BattleScene --> Qicao
    BattleScene --> MagicSet
    BattleScene --> ItemSet
    BattleScene --> After
    Sub --> KUI
    KUI --> Panels
    Panels --> Widgets
    KEvent --> Widgets
    Save --> Types
    Types --> Main
    Types --> Sub
    Types --> BattleScene
    RunNode --> Title
    RunNode --> Sub
    RunNode --> BattleScene
    Engine --> RunNode
```

---

## 5. 启动与主流程

### 5.1 从 `main` 到标题

`src/Application.cpp:100`：

```cpp
auto s = std::make_shared<KYS2TittleScene>();   // 开始界面
s->run();
```

`RunNode::run()` 负责：

1. 把自己加入 `RunNode::root_`；
2. 调用 `onEntrance()`；
3. 循环 `dealEventSelfChilds()` → `drawAll()` → `present()`；
4. 退出时 `onExit()` 并从 `root_` 移除。

### 5.2 标题画面的四个入口

`KYS2TittleScene::dealEvent`（`src/KYS2TittleScene.cpp:175-239`）根据 `active_child_` 分流：

```text
active_child_ == 0：新游戏
    → KYS2RandomRoleScene::run()
    → KYS2MainScene::forceEnterSubScene(9, 57)
    → KYS2MainScene::run()

active_child_ == 1：读取记录
    → KYS2UISave(type=1)::run()
    → 选择存档号 1/2/3
    → Save::load(编号-1)
    → KYS2MainScene::forceEnterSubScene(Save::cjID, -1)
    → KYS2MainScene::run()

active_child_ == 2：江湖介绍
    → KYS2IntrodScene::run()
    → reset() 回到标题

active_child_ == 3：退出
    → setExit(true)
```

### 5.3 启动流程图

```mermaid
flowchart TD
    Start["Application::main"] --> Title["KYS2TittleScene::run()"]
    Title --> Anim["updateInfo()<br/>背景/标题/卷轴动画"]
    Anim --> Wait["等待按钮点击"]
    Wait -->|新游戏| Random["KYS2RandomRoleScene::run()"]
    Random --> NewMain["KYS2MainScene::forceEnterSubScene(9,57)"]
    NewMain --> MainRun["KYS2MainScene::run()"]
    Wait -->|读取记录| SaveUI["KYS2UISave(type=1)::run()"]
    SaveUI -->|选择 1/2/3| Load["Save::load(n)"]
    Load --> Cj["读取 Save::cjID"]
    Cj --> MainRun
    Wait -->|介绍| Intro["KYS2IntrodScene::run()"]
    Intro --> Wait
    Wait -->|退出| Exit["setExit(true)"]
```

### 5.4 运行时主循环

```text
RunNode::run()
  ├─ onEntrance()                  // 场景进入（例：lightScene）
  └─ while (!exit_)
       ├─ dealEventSelfChilds(true)
       │    ├─ 反向遍历子节点 → checkStateSelfChilds()
       │    ├─ checkSelfState()     // 鼠标/键盘状态
       │    ├─ dealEvent(e)         // 场景自己的逻辑
       │    └─ onPressedOK/Cancel()
       ├─ drawAll()
       │    └─ root_ 中每个顶层节点 → drawSelfChilds()
       │         ├─ draw()          // 自己
       │         └─ 递归子节点
       ├─ checkFrame()
       └─ present()                 // SDL 渲染 + 帧率控制
```

KYS2 场景都只是这个循环里的一个节点，不需要自己写 `while` 主循环（除了事件/战斗内部的短动画循环）。

---

## 6. 场景层：Title / Intro / RandomRole / Main / Sub

### 6.1 `KYS2TittleScene`：动画标题

`KYS2TittleScene` 自己维护一整套动画参数（`src/KYS2TittleScene.h:33-64`）：

```cpp
int now_frame = 0;
int bg_id = 0;
int bg_start_frame, bg_final_frame;
int bg_start_alpha = 25, bg_step_alpha = 12, bg_alpha;

int title_start_frame, title_final_frame;
int title_start_id, title_final_id;
int title_now_id;
int title_x, title_y;

int paper_start_frame, paper_final_frame;
int paper_id;
int paper_rel_pos_x;
int paper_start_pos_x, paper_start_pos_y;
int paper_final_pos_x, paper_final_pos_y;
...
int ts_total_frame = 100;
int delay = 2;
```

`updateInfo()`（`src/KYS2TittleScene.cpp:123-163`）每帧推进：

1. 背景透明度 `bg_alpha` 从 `bg_start_alpha` 增加到 100；
2. 标题帧 `title_now_id` 从起始 id 递增到结束 id；
3. 卷轴 `paper_now_pos_x` 从起始位置移动到最终位置。

`draw()` 根据 `now_frame` 决定画哪些层，并用 `Engine::renderCopy` 拉伸卷轴。按钮在动画结束后才 `setAllChildVisible(true)`。

### 6.2 `KYS2IntrodScene`：静态介绍页

结构非常简单：

- 一个背景（`titlescene` 组，id 30）；
- 一张介绍图（id 31）；
- 一个“离开”按钮（id 10/11/12）。

`dealEvent` 只在按钮 `NodePress` 时 `setExit(true)`。

### 6.3 `KYS2RandomRoleScene`：建角

#### 随机属性

`setRoleProp`（`src/KYS2RandomRoleScene.cpp:95-113`）：

```cpp
r->N_L = rand_.rand_int(45) + 10;      // 内力上限
r->S_M = rand_.rand_int(30) + 30;      // 生命上限
r->L_D0 = rand_.rand_int(25) + 5;      // 力道
r->S_F = rand_.rand_int(25) + 5;       // 身法
r->H_T0 = rand_.rand_int(25) + 5;      // 护体
r->Y_L = rand_.rand_int(25) + 5;       // 医疗
r->Y_D = rand_.rand_int(25) + 5;       // 用毒
r->J_D = rand_.rand_int(25) + 5;       // 解毒
r->Q_Z = rand_.rand_int(25) + 5;       // 拳掌
r->Y_J = rand_.rand_int(25) + 5;       // 御剑
r->A_Q = rand_.rand_int(25) + 5;       // 暗器
r->W_X = rand_.rand_int(90) + 10;      // 悟性
r->F_Y = rand_.rand_int(90) + 10;      // 福缘

r->N_L0 = r->N_L;                       // 当前内力 = 上限
r->S_M0 = r->S_M;                       // 当前生命 = 上限
```

#### 姓名输入

- `name1_box`、`name2_box` 是两个 `KYS2InputBox`；
- 点击输入框时调用 `Engine::startTextInput()`，并 `setActivated(1)`；
- 确定时要求两栏都非空，拼成 `Name`，分别写入 `Name1`、`Name2`；
- 为空时弹出 `KYS2Tip`：“姓名不能为空”；
- 输入文本会经过 `OpenCCConverter::UTF8s2t` 转换成繁体，再拼接到 `text_`。

#### 输入框的 UTF-8 处理

`KYS2InputBox::getTextCharCount`（`src/KYS2InputBox.cpp:84-108`）：

```cpp
while (index < num_char)
{
    auto a = s[index];
    if (uint8_t(a))
    {
        index += 3;
    }
    else
    {
        index += 1;
    }
    num_zf += 1;
}
```

这段代码有一个明显 bug：`if (uint8_t(a))` 对 ASCII 字符也为真，因此会把 ASCII 也当成 3 字节字符跳过，导致字符数统计和截断不正确。正确逻辑应该是：

```cpp
if (uint8_t(a) >= 0x80) index += 3;   // 简单假设 UTF-8 三字节
else                   index += 1;
```

`getSomeCharFromText` 也有同样的判断问题。`dealEvent` 的退格逻辑则使用了 `uint8_t(text_.back()) < 128` 来判断 ASCII，逻辑相对正确：

```cpp
if (text_.size() >= 1 && uint8_t(text_.back()) < 128)
    text_.pop_back();
else if (text_.size() >= 1 && uint8_t(text_.back()) >= 128)
{
    text_.pop_back();
    text_.pop_back();
    text_.pop_back();
}
```

这实际上假设“中文 UTF-8 一定是 3 字节”，对基本汉字成立，对 emoji/生僻字不成立。

### 6.4 `KYS2MainScene`：大地图

`KYS2MainScene` 不是“角色在地图上行走”的实现，而是 **地点按钮列表**：

- 构造函数创建 9 个 `KYS2MSButton`，每个对应一个地点和事件 id：
  衡阳城、无量山洞、主角家、福威镖局、破庙、少林寺、武当派、华山派、明教总坛；
- `MSButton_arr` 与 `childs_` 顺序一一对应；
- `draw()` 只画背景 `bg` 组 id 0；
- `dealEvent()` 处理三类事情：
  1. `force_submap_ >= 0`：创建 `KYS2SubScene(force_submap_)`，设置强制事件，`run()`；
  2. `begin_event > -1`：调用 `KYS2Event::callKYS2Event(begin_event, this)`；
  3. 鼠标抬起时，根据 `active_child_` 找到 `MSButton_arr[active_child_]->getEvent()`，调用事件。

关键代码（`src/KYS2MainScene.cpp:106-152`）：

```cpp
void KYS2MainScene::dealEvent(BP_Event& e)
{
    if (force_submap_ >= 0)
    {
        auto sub_map = std::make_shared<KYS2SubScene>(force_submap_);
        sub_map->setForceBeginEvent(force_event_);
        sub_map->run();
        force_submap_ = -1;
        force_event_ = -1;
    }

    if (begin_event > -1)
    {
        int event_tmp = begin_event;
        begin_event = -1;
        KYS2Event::getInstance()->callKYS2Event(event_tmp, this);
    }

    if (e.type == BP_MOUSEBUTTONUP && active_child_ >= 0)
    {
        if (getChild(active_child_)->state_ == NodePress)
        {
            int event_id = MSButton_arr[active_child_]->getEvent();
            if (event_id > -1)
                KYS2Event::getInstance()->callKYS2Event(event_id, this);
        }
    }
}
```

`forceEnterSubScene(9, 57)` 是“新游戏”的固定入口：子场景 9（主角家）+ 事件 57。

### 6.5 `KYS2SubScene`：子场景

#### 从数据生成按钮

`KYS2SubScene::setID`（`src/KYS2SubScene.cpp:44-91`）：

```cpp
submap_id_ = id;
submap_info_ = Save::getInstance()->getKYS2SubMapInfo(submap_id_);

button_num = submap_info_->buttonCount;
has_ui = submap_info_->hasUI;
scene_begin_event_ = submap_info_->enter_event;

if (!childs_.empty())
{
    clearChilds();
    button_arr.clear();
}

for (int i = 0; i < button_num; i++)
{
    auto button = std::make_shared<KYS2SSButton>("title",
        submap_info_->tex_x[i], submap_info_->tex_y[i],
        0, 0,
        submap_info_->text_x[i], submap_info_->text_y[i],
        submap_info_->text_size[i],
        submap_info_->getChildText(i),
        submap_info_->normal_tex_id[i],
        submap_info_->unnormal_tex_id[i],
        submap_info_->unnormal_tex_id[i] + 1,
        submap_info_->trigger_event[i],
        submap_info_->head_id[i]);

    button_arr.push_back(button);
    addChild(button);
}

if (has_ui)
{
    auto subscene_ui = std::make_shared<KYS2UI>(SS_UI_WHOLE_POS_X,
        SS_UI_WHOLE_POS_Y);
    addChild(subscene_ui);
}
```

要点：

- 子场景的按钮完全由 `KYS2_SubMapInfo` 描述，不需要为每个场景写 C++ 类；
- 按钮的纹理 id、文字、坐标、事件 id、头像 id 都来自数据；
- `has_ui` 为真时，`KYS2UI` 作为 **最后一个子节点** 加入；
- 切换子场景时 `clearChilds()` 清空旧按钮和 UI，再重建。

#### 事件触发

`KYS2SubScene::dealEvent`（`src/KYS2SubScene.cpp:103-161`）：

```cpp
while (force_begin_event_ >= 0)
{
    int event_tmp = force_begin_event_;
    force_begin_event_ = -1;
    KYS2Event::getInstance()->callKYS2Event(event_tmp, this);
}

if (scene_begin_event_ >= 0)
{
    int event_tmp = scene_begin_event_;
    scene_begin_event_ = -1;
    KYS2Event::getInstance()->callKYS2Event(event_tmp, this);
}
```

- `force_begin_event_`：强制事件，用 `while` 处理“事件里又切换场景”的链式情况；
- `scene_begin_event_`：进入场景时的普通事件，只触发一次，触发后置 `-1`。

鼠标点击按钮时，有一个关键判断：

```cpp
if ((has_ui && active_child_ + 1 != getChildCount()) || !has_ui)
{
    auto button = dynamic_pointer_cast<KYS2SSButton>(getChild(active_child_));
    ...
}
```

因为 `KYS2UI` 是最后一个子节点，所以当 `has_ui` 为真时，最后一个 child 不是场景按钮，需要排除。这个判断依赖“UI 一定是最后一个 child”的约定，是典型的隐式约定。

#### 场景切换与退出

```cpp
void KYS2SubScene::forceExit()
{
    setVisible(false);
    setExit(true);
}

void KYS2SubScene::forceJumpKYS2SubScene(int submap_id)
{
    setID(submap_id);
}
```

`lightScene()` / `darkScene()` 用 `drawAndPresent` 叠加黑色遮罩，从 alpha 255 到 0（或反过来）做淡入淡出。

### 6.6 场景层结构图

```mermaid
classDiagram
    RunNode <|-- Scene
    Scene <|-- KYS2TittleScene
    Scene <|-- KYS2IntrodScene
    Scene <|-- KYS2RandomRoleScene
    Scene <|-- KYS2MainScene
    Scene <|-- KYS2SubScene
    RunNode <|-- KYS2UI
    RunNode <|-- KYS2AfterBattle

    KYS2MainScene --> KYS2MSButton : 9 个地点按钮
    KYS2SubScene --> KYS2SSButton : 动态按钮
    KYS2SubScene --> KYS2UI : has_ui
    KYS2TittleScene --> KYS2Button : 4 个入口
    KYS2RandomRoleScene --> KYS2InputBox : 姓名输入
```

---

## 7. 事件层：KYS2Event + KYS2Script

事件层是整个 KYS2 玩法的“胶水”：场景按钮只负责传入事件 id，真正的剧情、对话、战斗、场景切换、属性修改都由事件层完成。

### 7.1 `KYS2Event` 的角色

`KYS2Event` 是单例（`src/KYS2Event.h:21-32`）：

```cpp
class KYS2Event
{
private:
    KYS2Event();
    virtual ~KYS2Event();

public:
    static KYS2Event* getInstance()
    {
        static KYS2Event e;
        return &e;
    }

    static int shaolin_cf;
    ...
};
```

它长期持有这些 UI 对象：

```cpp
std::shared_ptr<RunNode> talk_box_;          // 对话容器
std::shared_ptr<KYS2Talk> talk_box_right_;   // 右侧对话
std::shared_ptr<KYS2Talk> talk_box_left_;    // 左侧对话
std::shared_ptr<KYS2TalkMenu> kys2_menu_;    // 选择菜单
std::shared_ptr<KYS2TalkMenuTip> kys2_menu_tip_; // 带提示的菜单
std::shared_ptr<KYS2Tip> kys2_tip_;          // 通用提示
std::shared_ptr<KYS2UIRestart> kys2_restart_; // 重开/结算
std::shared_ptr<KYS2DrawNode> KYS2Event_node_; // 事件绘制层
```

这些对象不是在每次事件里重新创建，而是复用。`callKYS2Event` 只负责把它们临时挂到 `root_` 上，事件结束后再移除。

### 7.2 `callKYS2Event` 的整体流程

`src/KYS2Event.cpp:147-260`：

```cpp
bool KYS2Event::callKYS2Event(int KYS2Event_id, RunNode* subscene, ...)
{
    bool ret = true;
    if (use_script_ == 0 &&
        (KYS2Event_id <= 0 || KYS2Event_id >= kdef_.size()))
        return false;

    subscene_ = dynamic_cast<KYS2SubScene*>(subscene);
    ...
    battle_subscene_ = dynamic_cast<KYS2BattleSceneTBG*>(subscene);

    RunNode::addIntoDrawTop(KYS2Event_node_);

    talk_box_->setExit(false);
    talk_box_->setVisible(true);
    RunNode::addIntoDrawTop(talk_box_);
    int p = 0;
    exit_ = false;
    int i = 0;

#define REGISTER_INSTRUCT(code, function) ...
    if (use_script_)
    {
        auto script = fmt1::format(GameUtil::PATH() + "script/event/ka{}.lua",
            KYS2Event_id);
        if (!filefunc::fileExist(script))
        {
            script = fmt1::format(GameUtil::PATH() +
                "script/oldKYS2event/oldevent_{}.lua", KYS2Event_id);
        }
        ret = KYS2Script::getInstance()->runKYS2Script(script) == 0;
    }
    else
    {
        auto e = kdef_[KYS2Event_id];
        ...
        while (i < e.size() && !exit_) { switch (e[i]) { ... } }
    }

    RunNode::removeFromDraw(talk_box_);
    RunNode::removeFromDraw(KYS2Event_node_);
    KYS2Event_node_->clear();
    ...
    return ret;
}
```

关键点：

1. **事件绘制层和对话层是临时顶层节点**：`addIntoDrawTop` 把它们放到 `root_` 最上面，保证盖住场景；
2. **两种执行模式**：
   - `use_script_ == 1`：执行 Lua 脚本；
   - `use_script_ == 0`：执行 `kdef_` 里的二进制指令；
3. **事件结束后清理**：移除对话层/绘制层，清空 `KYS2Event_node_`；
4. **`subscene_` / `battle_subscene_` 是弱引用**：只是 `dynamic_cast` 出来的裸指针，不拥有对象。

### 7.3 事件执行时序

```mermaid
sequenceDiagram
    participant Sub as KYS2SubScene
    participant Ev as KYS2Event
    participant Script as KYS2Script
    participant Root as RunNode::root_
    participant UI as Talk/Menu/Tip

    Sub->>Ev: callKYS2Event(event_id, this)
    Ev->>Root: addIntoDrawTop(KYS2Event_node_)
    Ev->>Root: addIntoDrawTop(talk_box_)
    alt use_script_ == 1
        Ev->>Script: runKYS2Script(oldKYS2event/oldevent_N.lua)
        Script->>UI: instruct_XX(...) 调用
        UI-->>Script: 返回值/等待点击
    else use_script_ == 0
        loop 指令流
            Ev->>Ev: switch(e[i]) + runner(...)
        end
    end
    Ev->>Root: removeFromDraw(talk_box_)
    Ev->>Root: removeFromDraw(KYS2Event_node_)
    Ev-->>Sub: ret
```

### 7.4 二进制模式：`switch + runner`

二进制模式的指令分发与旧 `Event` 类几乎一样：

```cpp
#define REGISTER_INSTRUCT(code, function) \
    { \
    case (code): \
        fmt1::print("{} ", #function); \
        runner(&KYS2Event::function, this, e, i); \
        break; \
    }
```

`runner` 通过 `FunctionTrait.h` 的成员函数指针萃取，自动计算参数个数并展开：

```cpp
template <typename F, typename C>
void runner(F f, C* c, const std::vector<int>& e, int& i)
{
    runner_impl(f, c, e, i,
        std::make_index_sequence<arg_counter<F, C>::value>{});
}
```

区别在于 KYS2 的 `switch` 只注册了少量新指令：

```cpp
REGISTER_INSTRUCT(71, ExitKYS2SubScene);
REGISTER_INSTRUCT(72, SetKYS2SubSceneChildVisible);
```

大量旧指令（1-70）没有实现，`default` 分支直接 `i += 1` 跳过。因此当前 KYS2 的二进制模式更像“残留 fallback”，实际玩法依赖 Lua 脚本。

### 7.5 特殊指令 50

`case 50` 做了特殊处理：

```cpp
case 50:
    if (e[i + 1] > 128)
    {
        if (1) { i += e[i + 6]; }
        else   { i += e[i + 7]; }
        i += 8;
    }
    else
    {
        instruct_50e(e[i + 1], e[i + 2], e[i + 3], e[i + 4],
                     e[i + 5], e[i + 6], e[i + 7], &e[i + 8]);
        i += 8;
    }
    break;
```

`instruct_50e` 是一个小型的“扩展指令虚拟机”，`x50[0x10000]` 作为它的内存：

```cpp
void KYS2Event::instruct_50e(int code, int e1, ..., int* code_ptr, int* code_value)
{
    switch (code)
    {
    case 0: x50[e1] = e2; break;                 // 赋值
    case 1: ... x50[index] = ...; break;          // 数组赋值
    case 2: ... x50[e5] = x50[index]; break;      // 数组取值
    case 3: ... x50[e3] = x50[e4] + index; break; // 基本运算
    // ...
    }
}
```

`e_GetValue(bit, t, x)` 用于在“立即数”和“x50 变量”之间选择：

```cpp
int e_GetValue(int bit, int t, int x)
{
    int i = t & (1 << bit);
    if (i == 0) return x;
    else        return x50[x];
}
```

这部分是为了兼容旧 KYS 的 50 号扩展指令，代码注释也写了“不表示推荐使用”。

### 7.6 Lua 模式：脚本从哪来

当前配置 `work/game/config/kysmod.ini`：

```ini
[game]
use_script=1
```

`Application::config()`（`src/Application.cpp:204`）把它传给事件单例：

```cpp
KYS2Event::getInstance()->setUseScript(game->getInt("game", "use_script", 0));
```

`callKYS2Event` 的路径选择：

```text
1. 先找 script/event/ka{id}.lua
2. 不存在则用 script/oldKYS2event/oldevent_{id}.lua
```

当前工程 `work/game/script/event` 不存在，所以实际执行的是：

```text
work/game/script/oldKYS2event/oldevent_{id}.lua
```

该目录下约有 1087 个 `oldevent_*.lua` 脚本。其中 `oldevent_0.lua` ~ `oldevent_65.lua` 是作者新写的 KYS2 事件脚本；这些脚本能正常驱动现有的 C++ 绑定，说明事件层、参数转换和 `instruct_XX` 注册链路已经过实际运行验证。

例如：

```lua
--function oldevent_1()
    instruct_00();
```

### 7.7 `KYS2Script` 的职责

`KYS2Script` 是 Lua 单例（`src/KYS2Script.h:12-24`）：

```cpp
class KYS2Script
{
public:
    KYS2Script();
    ~KYS2Script();
    static KYS2Script* getInstance()
    {
        static KYS2Script s;
        return &s;
    }
    lua_State* lua_state_ = nullptr;
    int runKYS2Script(const std::string& filename);
    int registerKYS2EventFunctions();
    ...
};
```

构造时：

```cpp
lua_state_ = luaL_newstate();
luaL_openlibs(lua_state_);
luaopen_base(lua_state_);
luaopen_table(lua_state_);
luaopen_math(lua_state_);
luaopen_string(lua_state_);
registerKYS2EventFunctions();
```

执行脚本：

```cpp
int KYS2Script::runKYS2Script(const std::string& filename)
{
    std::string content = strfunc::readStringFromFile(filename);
    fmt1::print("{}\n", content.c_str());
    std::transform(content.begin(), content.end(), content.begin(), ::tolower);
    luaL_loadbuffer(lua_state_, content.c_str(), content.size(), "code");
    int r = lua_pcall(lua_state_, 0, 0, 0);
    if (r)
        fmt1::print("\nError: {}\n", lua_tostring(lua_state_, -1));
    return r;
}
```

注意：**整个脚本会先转成小写**，所以脚本里的函数名、变量名都不区分大小写（只要 Lua 注册名也是小写）。

### 7.8 `instruct_XX` 是怎么注册的

`KYS2Script.cpp:105-129`：

```cpp
#define REGISTER_INSTRUCT_ALIAS(name, function) \
    { \
        auto function = [](lua_State* L) -> int \
        { \
            if (KYS2Event::getInstance()->isExiting()) { return 0; } \
            constexpr std::size_t arg_count = \
                arg_counter<decltype(&KYS2Event::function), KYS2Event>::value; \
            std::array<int, arg_count> args; \
            for (int i = 0; i < arg_count; i++) \
            { \
                args[i] = kys2_lua_tonumber1(L, i + 1); \
            } \
            return runner(&KYS2Event::function, \
                          KYS2Event::getInstance(), args, L); \
        }; \
        std::string name_str = name; \
        std::transform(name_str.begin(), name_str.end(), \
                       name_str.begin(), ::tolower); \
        lua_register(lua_state_, name_str.c_str(), function); \
    }

#define REGISTER_INSTRUCT(function) \
    REGISTER_INSTRUCT_ALIAS(#function, function)
```

`KYS2EventMacro.h` 定义别名：

```cpp
#define instruct_00 my_blank
#define instruct_71 ExitKYS2SubScene
#define instruct_72 SetKYS2SubSceneChildVisible
#define instruct_73 SetKYS2MainSceneChildVisible
...
#define instruct_103 BattleTBG
```

`KYS2Script.cpp` 同时注册了 **真实函数名** 和 **instruct_XX 别名**：

```cpp
REGISTER_INSTRUCT(ExitKYS2SubScene);   // Lua 名：exitkys2subscene
REGISTER_INSTRUCT(instruct_71);        // Lua 名：instruct_71
```

因此脚本里写 `instruct_71(...)` 或 `exitkys2subscene(...)` 都可以。

### 7.9 参数处理：int 与 string 两条路

#### 纯 int 参数

通用宏用 `std::array<int, arg_count>` 保存参数，靠 `runner` 的模板展开调用成员函数：

```cpp
constexpr std::size_t arg_count =
    arg_counter<decltype(&KYS2Event::function), KYS2Event>::value;
std::array<int, arg_count> args;
for (int i = 0; i < arg_count; i++)
    args[i] = kys2_lua_tonumber1(L, i + 1);
return runner(&KYS2Event::function, KYS2Event::getInstance(), args, L);
```

- `arg_counter` 从成员函数指针类型里数出参数个数；
- `std::array<int, N>` 的 `N` 是编译期常量；
- `runner` 的 `void` / `bool` 两个重载通过 SFINAE 选择；
- `void` 返回 0 个 Lua 结果，`bool` 用 `lua_pushboolean` 返回 1 个结果。

#### 带 string 参数

`std::array<int, N>` 装不下 `std::string`，所以带字符串的函数全部 **手写绑定**。例如 `newtalk`（`src/KYS2Script.cpp:253-265`）：

```cpp
auto newTalk = [](lua_State* L) -> int
{
    std::vector<int> args(3);
    for (int i = 1; i < 3; i++)
        args[i] = lua_tonumber(L, i + 1);

    std::string str(lua_tostring(L, 1));
    KYS2Event::getInstance()->newTalk(str, args[1], args[2]);
    return 0;
};
lua_register(lua_state_, "newtalk", newTalk);
```

要点：

- Lua 参数索引从 **1** 开始；
- `lua_tostring(L, 1)` 返回 `const char*`，必须立即构造 `std::string` 拷贝；
- `lua_tonumber(L, 2/3)` 读数字；
- `return 0` 表示没有返回值。

其他手写绑定包括：

| Lua 名称 | C++ 函数 | 参数类型 |
|---|---|---|
| `newtalk` | `KYS2Event::newTalk` | string + int + int |
| `talktip` | `TalkTip` | string |
| `playavpos` | `playAVwithPos` | string + string + 4 int |
| `play_av_text` | `playAVwithText` | string + 11 int |
| `drawnode_av` | `DrawNodeAV` | 4 string + 2 int |
| `drawnode_av_alpha` | `DrawNodeAVwithAlpha` | 4 string + 2 int |
| `dead_some_people` | `DeadSomeDrawNode` | string + int |
| `talkmenu` | `TalkMenu` | string + int + int，返回 int |
| `add_text_rect` | `AddTextRect` | string + 4 int |
| `talkmenutip` | `TalkMenuTip` | 2 string + 2 int，返回 int |
| `setrolemenpai` | `setMenPai` | string |
| `setrolechenhao` | `setChenhao` | string |
| `setssbutton_name` | `SetKYS2SubSceneAChildText` | int + string |
| `get_rolename` | `getRoleName` | 无参，返回 string |
| `get_rolemenpai` | `getRoleMenpai` | 无参，返回 string |
| `getcf` | `getCFcount` | 无参，返回 int |
| `get_roleprop` | `getRoleProp` | int，返回 int |
| `get_baseprop` | `getBaseProp` | int，返回 int |
| `get_randint` | `getRandInt` | int，返回 int |

返回值处理：

```cpp
// 返回 int
lua_pushinteger(L, r);
return 1;

// 返回 string
lua_pushstring(L, str.c_str());
return 1;

// 无返回值
return 0;
```

### 7.10 反射式字段读写：`rModifier`

`KYS2Script.cpp:11-56` 的 `rModifier` 允许 Lua 按字段名读写存档结构：

```cpp
int rModifier(auto data_name, auto getDataFromIndex, lua_State* L)
{
    int index = lua_tonumber(L, 1);
    std::string name = lua_tostring(L, 2);
    int n = lua_gettop(L);

    for (auto& info : NewSave::getFieldInfo(data_name))
    {
        if (name == info.name)
        {
            char* p = (char*)(std::invoke(getDataFromIndex,
                                          Save::getInstance(), index))
                      + info.offset;
            if (info.type == 0)   // int
            {
                if (n == 2) lua_pushnumber(L, *(int*)p);
                else        *(int*)p = lua_tonumber(L, 3);
            }
            else                  // char[]
            {
                if (n == 2) lua_pushstring(L, p);
                else
                {
                    std::string str = lua_tostring(L, 3);
                    memset(p, 0, info.length);
                    memcpy(p, str.c_str(), str.size());
                }
            }
            break;
        }
    }
    return (n == 2) ? 1 : 0;
}
```

调用方式：

```cpp
auto getRole = [](lua_State* L)
{
    return rModifier("Role", &Save::getRole, L);
};
```

- `data_name` 选择字段表（`"Role"`、`"Item"`、`"Magic"` 等）；
- `getDataFromIndex` 是成员函数指针，`std::invoke` 调用它拿到对象指针；
- 通过字段表里的 `offset` 直接定位成员，实现“按名字访问”的简易反射；
- `int` 字段用 `lua_pushnumber` / `lua_tonumber`；
- `char[]` 字段用 `lua_pushstring` / `lua_tostring` + `memset/memcpy`。

当前 KYS2Script 中 `getrole`、`getitem`、`getmagic` 等注册被注释掉了，说明这条反射接口还没有完全启用。

### 7.11 事件 API 分类

`KYS2Event.h` 暴露的函数可以按用途分组：

#### 对话/菜单

- `newTalk(content, head_id, style)`
- `TalkTip(content)`
- `TalkMenu(content, head_id, style)` → 返回选项索引
- `TalkMenuTip(content1, content2, head_id, style)`
- `UIRestart()`

#### 场景控制

- `ExitKYS2SubScene()`
- `JumpIntoAnotherSubScene(id)`
- `SetKYS2SubSceneChildVisible()`
- `SetKYS2MainSceneChildVisible()`
- `SetKYS2SubSceneAChildVisible1(i, v)`
- `SetKYS2SubSceneChildVisible1(v)`
- `SetKYS2MainSceneChildVisible1(v)`
- `SetKYS2SubSceneAChildEvent(i, e)`
- `SetKYS2SubSceneAChildText(i, str)`
- `SetSubSceneForceEvent(id)`
- `SetSubSceneBeginEvent(id)`
- `MSforceIntoSS(id, event_id)`
- `MSDarkScene()`
- `SSDarkScene()` / `SSLightScene()`

#### 角色/存档属性

- `getRoleName()` / `getRoleMenpai()`
- `setMenPai(s)` / `setChenhao(s)`
- `getRoleProp(offset)` / `setRoleProp(offset, v)`
- `getBaseProp(offset)` / `setBaseProp(offset, v)`
- `RoleSFLimit(limit)`
- `getRandInt(i)`
- `getCFcount()` / `setCFcount()`

#### 战斗

- `KYS2TryBattle(id)`
- `BattleIns()`
- `BattleTBG()`
- `setBattleState(s)`
- `setBattleTBG_Frame_Pos(frame, x, y)`
- `setBattleRole_Frame_Pos(frame, x, y)`

#### 绘制/动画

- `addDrawNodeInfo(id, x, y)`
- `delDrawNodeInfo(num)`
- `clearDrawNodeInfo()`
- `deadDrawNodeInfo(num, frame)`
- `ChangeDrawNodeInfoAV(num, start, total)`
- `DelayFrame(frame)`
- `DrawNodeAV(...)` / `DrawNodeAVwithAlpha(...)`
- `DeadSomeDrawNode(...)`
- `AddTextRect(...)`
- `playAV(...)` / `playAVwithPos(...)` / `playAVwithText(...)`

### 7.12 一个事件脚本的典型形态

以 `oldevent_1000.lua` 为例：

```lua
--function oldevent_1000()

    if instruct_5(2,0) == false then
        ...
    end
```

- `instruct_5` 对应某个 C++ 成员函数（如果注册了的话）；
- 返回值是 C++ 的 `bool`，通过 `lua_pushboolean` 变成 Lua 布尔；
- 控制流由 Lua 的 `if` 负责，不需要 C++ 的跳转偏移。

这与二进制模式的 `bool` 指令形成对比：

```text
Lua 模式：C++ 返回 bool → Lua if 决定跳转
二进制模式：C++ 返回 bool → runner_impl 读 e[i]/e[i+1] 修改指令指针
```

---

## 8. 数据层：KYS2_* 结构与 SQLite 存档

### 8.1 KYS2 的核心数据结构

#### `KYS2_RoleSave` / `KYS2_Role`

`src/Types.h:665-842` 定义了一个非常“数据导向”的角色结构：

```cpp
struct KYS2_RoleSave
{
    int ID;
    char Name[20];
    char Name1[10];
    char Name2[10];

    int S_W;
    int Y_Z;
    int X_Y;
    char MenPai[15];
    char Chenhao[20];

    int N_L;
    int N_L0;
    int S_M;
    int S_M0;
    int S_F;
    int L_D0;
    int BQL_D;
    int H_T0;
    int HJH_T;
    int Y_L;
    int Y_D;
    int J_D;
    int Q_Z;
    int Y_J;
    int A_Q;
    int W_X;
    int F_Y;
    int NL;
    int JYZ;
    int XXD;
    int LV;

    int lv_xingyi;
    int exp_xingyi;
    int lv_luohan;
    int exp_luohan;
    // ... 大量武功等级/经验
    int no_tj;
    int no_jsj;
    // ... 大量剧情/物品标志
};
```

从使用处可以确定的字段语义：

| 字段 | 含义 | 证据 |
|---|---|---|
| `S_M` / `S_M0` | 生命上限 / 当前生命 | 战斗失败判断 `role->S_M0 <= 0`；UI 血条 |
| `N_L` / `N_L0` | 内力上限 / 当前内力 | UI 内力条；`KYS2MagicButton` 检查 `N_L0` |
| `L_D0` + `BQL_D` | 力道 | `get_role_attack_shanhai` 伤害公式 |
| `H_T0` + `HJH_T` | 护体 | 属性面板 |
| `S_F` | 身法 | 气槽速度 `setbySF` |
| `Q_Z` / `Y_J` / `A_Q` | 拳掌 / 御剑 / 暗器 | 属性面板；伤害加成 |
| `Y_L` / `Y_D` / `J_D` | 医疗 / 用毒 / 解毒 | 属性面板 |
| `W_X` / `F_Y` | 悟性 / 福缘 | 属性面板 |
| `Y_Z` | 银两 | 商店 `role->Y_Z < price` |
| `LV` | 等级 | 存档界面、属性面板 |
| `JYZ` | 经验值 | 属性面板“经验” |
| `XXD` | 修炼点 | 内功升级消耗 |
| `lv_*` / `exp_*` | 各武功等级/经验 | `KYS2MagicSet` 按类型取对应字段 |
| `no_*` | 剧情/装备/物品标志 | 商店购买后置 1，属性/剧情判断 |

`KYS2_Role` 只是空继承：

```cpp
struct KYS2_Role : public KYS2_RoleSave
{
};
```

#### `KYS2_SubMapInfoSave` / `KYS2_SubMapInfo`

`src/Types.h:561-636`：

```cpp
struct KYS2_SubMapInfoSave
{
    int ID;
    char Name[30];

    int enter_event;
    int buttonCount;
    int hasUI;

    int tex_x[SCENE_MAX_BUTTON_COUNT];
    int tex_y[SCENE_MAX_BUTTON_COUNT];
    int text_x[SCENE_MAX_BUTTON_COUNT];
    int text_y[SCENE_MAX_BUTTON_COUNT];

    int normal_tex_id[SCENE_MAX_BUTTON_COUNT];
    int unnormal_tex_id[SCENE_MAX_BUTTON_COUNT];

    int text_size[SCENE_MAX_BUTTON_COUNT];
    int trigger_event[SCENE_MAX_BUTTON_COUNT];
    int head_id[SCENE_MAX_BUTTON_COUNT];

    char text1[15];
    char text2[15];
    // ... text3 ~ text8
};
```

`SCENE_MAX_BUTTON_COUNT = 8`（`src/Types.h:82`），所以每个子场景最多 8 个按钮。

`getChildText(i)` 把 `text1`~`text8` 按索引转成 `std::string`，`KYS2SubScene::setID` 用它设置按钮文字。

#### `KYS2_Item` / `KYS2_Shop` / `KYS2_Neigong` / `KYS2_Head`

- `KYS2_ItemSave`：ID、Name、type、HP/MP/MaxHP/MaxMP 系数、addLD/addHT/addSF/addQZ/addYJ/addAQ。
- `KYS2_ShopSave`：Name、intro、price。
- `KYS2_NeigongSave`：ID、Name、final_magic、各种 factor/add 属性。
- `KYS2_HeadSave`：Name1、Name2、ID（头像名字/编号）。

这些结构在 `game_data.cpp` 里有一份硬编码默认值（例如 `kys2Shop` 的铁剑/布衣/铁甲/飞镖、各种丹药/酒/秘籍），同时也会从 SQLite 读取。

### 8.2 内存中的两级容器

`Save` 为 KYS2 数据维护两套容器（`src/Save.h:67-86`）：

```cpp
// 实际存储
std::vector<KYS2_Role> kys2_roles_mem_;
std::vector<KYS2_Neigong> kys2_neigongs_mem_;
std::vector<KYS2_Head> kys2_heads_mem_;
std::vector<KYS2_Shop> kys2_shops_mem_;
std::vector<KYS2_Item> kys2_items_mem_;
std::vector<KYS2_SubMapInfo> kys2_submapinfos_mem_;

// 指针索引（大部分时候使用）
std::vector<KYS2_Role*> kys2_roles_;
std::vector<KYS2_Neigong*> kys2_neigongs_;
std::vector<KYS2_Head*> kys2_heads_;
std::vector<KYS2_Shop*> kys2_shops_;
std::vector<KYS2_Item*> kys2_items_;
std::vector<KYS2_SubMapInfo*> kys2_submapinfos_;
```

`updateAllPtrVector()` 在加载后重建指针向量：

```cpp
toPtrVector(kys2_roles_mem_, kys2_roles_);
toPtrVector(kys2_neigongs_mem_, kys2_neigongs_);
...
```

这样做的原因：

- `std::vector<KYS2_Role>` 适合存储、整体保存；
- `std::vector<KYS2_Role*>` 适合按 id 快速访问，且指针稳定（只要 `kys2_roles_mem_` 不再扩容）；
- 场景/事件/UI 全部用 `KYS2_Role*`、`KYS2_SubMapInfo*`，避免拷贝大结构。

访问器（`src/Save.h:157-205`）做边界检查：

```cpp
KYS2_Role* getKYS2Role(int i)
{
    if (i < 0 || i >= kys2_roles_.size()) return nullptr;
    return kys2_roles_[i];
}
```

### 8.3 SQLite 存档

`Save::saveRToDB(sqlite3* db)`（`src/Save.cpp:499-518`）：

```cpp
NewSave::SaveDBKYS2RoleSave(db, kys2Role);
NewSave::SaveDBKYS2NeigongSave(db, kys2Neigong);
NewSave::SaveDBKYS2HeadSave(db, kys2Head);
NewSave::SaveDBKYS2ShopSave(db, kys2Shop);
NewSave::SaveDBKYS2ItemSave(db, kys2Item);
NewSave::SaveDBKYS2SubMapInfoSave(db, kys2SubMapInfo);
```

加载：

```cpp
NewSave::LoadDBKYS2RoleSave(db, kys2_roles_mem_);
NewSave::LoadDBKYS2NeigongSave(db, kys2_neigongs_mem_);
...
updateAllPtrVector();
```

数据库文件：

```text
work/game/save/0.db
work/game/save/1.db
work/game/save/2.db
```

`Save::load(num)`：

```cpp
loadRFromDB(num);
loadSD(num);
makeMapsAndRepairID();
```

### 8.4 `NewSave` 的字段偏移表

`NewSave` 用一张 `FieldInfo` 表描述每个结构体的字段：

```cpp
struct FieldInfo
{
    std::string name;
    int type;      // 0-int, 1-char[]
    int offset;
    size_t length;
    int col = -1;
};
```

`src/NewSave.cpp:8-10`：

```cpp
#define GET_OFFSET(field) (int((char*)(&(a.field)) - (char*)(&a)))
#define BIND_FIELD_INT(key, field) \
    FieldInfo(key, 0, GET_OFFSET(field), sizeof(a.field))
#define BIND_FIELD_TEXT(key, field) \
    FieldInfo(key, 1, GET_OFFSET(field), sizeof(a.field))
```

例如 KYS2 角色字段：

```cpp
BIND_FIELD_TEXT("姓名", Name),
BIND_FIELD_TEXT("姓", Name1),
BIND_FIELD_TEXT("名", Name2),
BIND_FIELD_TEXT("门派", MenPai),
BIND_FIELD_TEXT("称号", Chenhao),
```

`writeValues` / `readValues` 使用 `(char*)&data + info.offset` 直接读写内存，再映射到 SQLite 的列。

### 8.5 数据流图

```mermaid
flowchart LR
    DB["save/*.db<br/>SQLite"] -->|LoadDBKYS2*| Mem["Save::kys2_*_mem_<br/>vector<KYS2_...>"]
    Mem -->|toPtrVector| Ptr["Save::kys2_*<br/>vector<KYS2_...*>"]
    Ptr -->|getKYS2Role / getKYS2SubMapInfo| Scenes["KYS2 场景/事件/UI"]
    Scenes -->|修改数据| Ptr
    Ptr -->|SaveDBKYS2*| DB

    GameData["game_data.cpp<br/>硬编码默认值"] --> Mem
```

### 8.6 硬编码默认数据

`game_data.cpp` 里直接构造了：

- `kys2Role`：一个“独孤求败”默认角色；
- `kys2Neigong`：吐纳心法、易筋心法；
- `kys2Head`：一批头像名字；
- `kys2Shop`：铁剑、布衣、铁甲、飞镖、丹药、酒、秘籍等；
- `kys2Item`：大还丹；
- `kys2SubMapInfo`：衡阳城、武馆、医馆、客栈、刘府、少林、武当、华山、明教等场景的按钮布局。

这些数据既是“新游戏”的初始数据，也是数据库缺失时的 fallback。它们也解释了为什么 KYS2 的很多坐标、按钮 id、场景 id 是硬编码的。

---

## 9. UI 层：KYS2UI 与各功能面板

### 9.1 `KYS2UI`：状态栏 + 六个页签

`KYS2UI` 是子场景里的“角色状态栏/功能入口”（`src/KYS2UI.h:11-36`）：

```cpp
class KYS2UI : public RunNode
{
public:
    KYS2UI();
    KYS2UI(int pos_x, int pos_y);
    ~KYS2UI();

    virtual void onEntrance() override {};
    virtual void draw() override;
    virtual void dealEvent(BP_Event& e) override;
    virtual void onPressedOK() override {};

private:
    int current_head_ = 0;
    std::shared_ptr<KYS2UIRoleProp> property_ui;
    std::shared_ptr<KYS2UIMagic> magic_ui;
    std::shared_ptr<KYS2UI_Item> item_ui;
    std::shared_ptr<KYS2UINeigong> neigong_ui;
    std::shared_ptr<KYS2UISave> save_ui;
    std::shared_ptr<KYS2UICancel> cancel_ui;
};
```

构造函数（`src/KYS2UI.cpp:10-61`）做了两件事：

1. 创建 6 个功能面板；
2. 创建 6 个页签按钮 + 状态栏绘制。

#### 关键设计：`childs_[0]` 是“当前面板槽位”

```cpp
property_ui = std::make_shared<KYS2UIRoleProp>(...);
property_ui->setVisible(false);
addChild(property_ui);              // childs_[0]

magic_ui = std::make_shared<KYS2UIMagic>(...);
magic_ui->setVisible(false);
magic_ui->forceActiveChild(0);      // 不 addChild
...
auto property_button = std::make_shared<KYS2Button>(...);
addChild(property_button);          // childs_[1]
auto magic_button = std::make_shared<KYS2Button>(...);
addChild(magic_button);             // childs_[2]
...
```

切换面板时（`src/KYS2UI.cpp:78-118`）：

```cpp
if (getChild(1)->state_ == NodePress)
{
    property_ui->setVisible(true);
    childs_[0] = property_ui;
}
else if (getChild(2)->state_ == NodePress)
{
    magic_ui->setVisible(true);
    magic_ui->forceActiveChild(0);
    childs_[0] = magic_ui;
}
else if (getChild(3)->state_ == NodePress)
{
    item_ui->setVisible(true);
    item_ui->forceActiveChild(0);
    childs_[0] = item_ui;
}
...
```

这里的约定是：

- `childs_[0]` 永远保留给“当前显示的功能面板”；
- `childs_[1]` ~ `childs_[6]` 永远是 6 个页签按钮；
- 所有面板都预创建好，由成员 `shared_ptr` 持有，**即使不在 `childs_` 里也不会被销毁**；
- 切换时只替换 `childs_[0]`，页签索引不变，所以 `active_child_` 的编号稳定。

这是一个非常实用的“槽位”技巧，避免了动态增删子节点导致索引变化。

#### 状态栏绘制

`KYS2UI::draw()`（`src/KYS2UI.cpp:120-165`）绘制：

- 状态栏底板（`title` id 3）；
- 头像框（id 4）；
- 姓名、称号；
- “生命/内力/经验”文字；
- 三条槽（id 5）；
- “下一级”按钮底图（id 6）。

数值来自 `Save::getInstance()->getKYS2Role(0)`。

### 9.2 各功能面板

#### `KYS2UIRoleProp`：属性面板

- 构造函数只创建一个关闭按钮；
- `draw()` 一次性绘制角色姓名、等级、门派、称号、生命/内力、福缘、声望、悟性、力道、护体、身法、拳掌、御剑、暗器、医疗、用毒、解毒、银两；
- 数值全部来自 `KYS2_Role`；
- `dealEvent()` 在按钮按下时 `setVisible(false)`。

注意：构造函数接收 `pos_x/pos_y` 但 **没有使用**，坐标仍然用 `game_data.h` 里的常量。

#### `KYS2UIMagic`：武功面板

- 创建 5 个类别按钮（拳/掌/指/剑/内）+ 取消按钮；
- `draw()` 根据 `active_child_` 选择类别，从 `KYS2_Role` 的 `lv_xingyi`、`lv_luohan` 等字段读取武功等级；
- `drawMagic(magic_level[], magic_icon[], magic_name[])` 逐行绘制图标、名称、等级；
- 未学会的武功显示 `magic` 组 id 0（“封”图标）。

#### `KYS2UI_Item`：物品面板容器

同样使用“槽位 0”模式（`src/KYS2UI_Item.cpp:9-42`）：

```cpp
equip_ui = std::make_shared<KYS2UIEquip>(...);
equip_ui->setVisible(true);
addChild(equip_ui);                 // childs_[0]

dan_ui = std::make_shared<KYS2UIDan>(...);
dan_ui->setVisible(false);          // 不 addChild
plot_ui = std::make_shared<KYS2UIPlot>(...);
plot_ui->setVisible(false);         // 不 addChild

auto ui_item_button_equip = ...; addChild(...);  // childs_[1]
auto ui_item_button_dan = ...;   addChild(...);  // childs_[2]
auto ui_item_button_plot = ...;  addChild(...);  // childs_[3]
auto ui_item_button_cancel = ...; addChild(...); // childs_[4]
```

切换时 `childs_[0] = equip_ui/dan_ui/plot_ui`，与 `KYS2UI` 完全同构。

#### `KYS2UIEquip`：装备面板

- 创建武器按钮（`NUM_ITEM_ATTACK`）+ 防具按钮（`NUM_ITEM_DEFEND`）；
- “卸兵”“卸甲”按钮；
- 从 `role->no_tj` 开始的连续 `int` 字段读取装备标志；
- 特殊处理：`i==9` 的“金丝甲”复用 `no_jsj`（`equip_item1 + 1`）；
- 点击装备按钮时，设置 `role->EqUIp0/EqUIp1` 等字段（代码后半部分）。

#### `KYS2UIDan`：丹药面板

- 创建 `NUM_ITEM_DAN` 个按钮；
- 从 `role->no_jcy` 开始的连续 `int` 字段读取数量；
- 点击时数量减一，调用 `ItemDan_Adv(index + NUM_ITEM_EQUIP)`；
- `ItemDan_Adv` 目前是空实现，说明丹药效果还没接完；
- 悬停某些丹药时显示“战斗中可使用”提示框。

#### `KYS2UIPlot`：剧情物品面板

- 只读显示 `role->no_jpxst` 开始的 14 个剧情物品标志；
- 没有交互按钮；
- 名称数组硬编码（金盆洗手帖、笑傲江湖谱等）。

#### `KYS2UINeigong`：内功面板

- 16 个内功按钮，4 列 × 4 行；
- 从 `role->lv_tnxf` 开始的连续 `int` 字段读取等级；
- 点击已学内功且 `XXD > 0` 时，等级 +1、修炼点 -1，调用 `ItemNeigong_Adv`；
- `ItemNeigong_Adv` 根据内功种类修改角色属性（部分分支已实现，部分为空）。

#### `KYS2UISave`：存档/读档面板

- `type == 0`：保存模式；`type == 1`：读取模式；
- 三个记录按钮 + 取消按钮；
- 保存模式调用 `Save::saveRToDB(0/1/2)`；
- 读取模式 `exitWithResult(1/2/3)`，由标题场景处理实际加载；
- `draw()` 调用 `getSaveInfo()` 读取三个存档的等级/门派/文件时间。

#### `KYS2UICancel`：退出确认

- “确定” → `exitAll(1)`，退出整个 UI 层；
- “取消” → `setVisible(false)`；
- 文案：“你真的决定要退出江湖吗？”

#### `KYS2UIRestart`：重开/结算演出

- 继承 `RunNode`，设置 `full_window_ = 1`；
- 第一次 `dealEvent` 时播放 5 段淡入动画（4 段文字 + 按钮）；
- 动画结束后按钮可点击；
- 点击按钮 `exitAll(1)`，回到上一层 `run()`。

### 9.3 控件层次

```mermaid
classDiagram
    RunNode <|-- KYS2TextBox
    KYS2TextBox <|-- KYS2Button
    KYS2TextBox <|-- KYS2MSButton
    KYS2TextBox <|-- KYS2SSButton

    RunNode <|-- KYS2MagicButton
    KYS2MagicButton <|-- KYS2AttackButton
    KYS2MagicButton <|-- KYS2ExitButton
    KYS2MagicButton <|-- KYS2ItemButton
    RunNode <|-- KYS2MagicSelectButton

    RunNode <|-- KYS2Talk
    RunNode <|-- KYS2TalkMenu
    KYS2TalkMenu <|-- KYS2TalkMenuTip
    RunNode <|-- KYS2Tip
    RunNode <|-- KYS2DrawNode
    RunNode <|-- KYS2InputBox
```

### 9.4 `KYS2Button`：图片按钮

`KYS2Button` 继承 `TextBox`，有三个纹理 id：

```cpp
texture_normal_id_;
texture_pass_id_;
texture_press_id_;
```

`draw()` 根据 `state_` 选择：

```cpp
if (state_ == NodePass)  id = texture_pass_id_;
else if (state_ == NodePress) id = texture_press_id_;
```

如果没有显式设置 `w_`/`h_`，第一次绘制时自动读取纹理尺寸：

```cpp
if (w_ * h_ == 0)
{
    auto tex = TextureManager::getInstance()->getTexture(
        texture_path_, texture_normal_id_);
    if (tex) { tex->load(); w_ = tex->w; h_ = tex->h; }
}
```

`dealEvent()` 在鼠标抬起且落在按钮范围内时设置 `result_ = 0`。

### 9.5 `KYS2MSButton`：大地图地点按钮

`KYS2MSButton` 不画图片，而是画一个 **黄色边框 + 半透明内框**：

```cpp
Engine::fillColor(color_out_rect, x_-1, y_-1, w_+2, 1);   // 上
Engine::fillColor(color_out_rect, x_-1, y_+h_, w_+2, 1);  // 下
Engine::fillColor(color_out_rect, x_-1, y_, 1, h_);       // 左
Engine::fillColor(color_out_rect, x_+w_, y_, 1, h_);      // 右
Engine::fillColor(color_inner_rect, x_, y_, w_, h_);      // 内
```

鼠标经过/按下时边框变绿、内框变白。它额外保存 `trigger_event_`，供 `KYS2MainScene` 查询。

### 9.6 `KYS2SSButton`：子场景按钮

- 有 normal/pass/press 三态纹理；
- 可选头像：`head_id_ != -1` 时叠加 `head` 组头像；
- `head_id_ > 80` 用 28×29 的小头像，否则用 65×83 的大头像；
- 保存 `trigger_event_`，供 `KYS2SubScene` 查询；
- 点击时打印坐标调试信息。

### 9.7 `KYS2MagicButton`：武功按钮

状态机：

```cpp
enum MAGIC_BUTTON_STATE
{
    UNLEARNED,   // 未学会
    LIMITED,     // 学会但气槽/内力不足
    NORMAL       // 可用
};
```

`setbyQicao(qicao)`（`src/KYS2MagicButton.cpp:32-50`）：

```cpp
if (lv_ < 1) { magic_state = UNLEARNED; return; }

auto role = Save::getInstance()->getKYS2Role(0);
if (qicao < need_qicao_ || need_mp_ * lv_ > role->N_L0)
{
    magic_state = LIMITED;
    return;
}
magic_state = NORMAL;
```

绘制：

- `UNLEARNED`：`magic` 组 id 0（封）；
- `LIMITED`：正常图标 + 灰色半透明遮罩；
- `NORMAL`：正常图标。

`KYS2AttackButton`、`KYS2ExitButton`、`KYS2ItemButton` 都继承它，只重写 `draw()` / `setbyQicao()`。

### 9.8 `KYS2DrawNode`：通用绘制层

`KYS2DrawNode` 用一个 `Info` 数组表示“若干张图/文字”：

```cpp
struct Info
{
    int type = 0;       // 0/1 图片，2 文字
    int x = 0, y = 0;
    std::string text;
    int num = 0;        // 纹理 id
    int alpha = 255;
    int need_white = 0;
    int alpha1 = 255;
    int font_size = 20;
    int text_w = 0, text_h = 0;
    BP_Color color = {255,255,255,255};
    std::string path = "";
};

std::vector<Info> Infos;
```

能力：

- `addPicInfo(num, x, y)`：加一张图；
- `addPicInfotype2(text, num, x, y, alpha)`：加一段文字；
- `delNumPic(num)`：删除第 num 项；
- `picInfoAnimation(num, start, total)`：逐帧改纹理 id；
- `picDeadAnimation(num, total)`：闪烁 + 半透明，最后删除；
- `setSomePicPositionAndID(...)`：按 `|` 分隔的数组批量改 id/位置；
- `manyPicDeadAnimation(...)`：批量死亡动画。

`KYS2Event` 的 `KYS2Event_node_` 就是它，事件里的 `instruct_79..84` 全部操作它。

---

## 10. 战斗层：三种战斗场景与状态机

KYS2 战斗目前有三个不同的场景类，用途不同：

| 类 | 用途 | 特点 |
|---|---|---|
| `KYS2BattleSceneIns` | 战斗教学/说明 | 全屏黑底，10 页提示，点击翻页 |
| `KYS2BattleScene` | 主战斗系统 | 血条/内力条/气槽/招式栏/道具栏/敌人/特效 |
| `KYS2BattleSceneTBG` | 演出型战斗 | 背景帧 + 角色帧状态机，触发事件 65 |

### 10.1 `KYS2BattleSceneIns`：教学层

构造时准备 10 组提示数据（`src/KYS2BattleSceneIns.cpp:70-95`）：

```cpp
tip_icon_x = {124,324,126,66,12,250,310,120,49,89};
tip_icon_y = {21,21,82,343,408,379,429,380,424,463};
tip_icon_id = {46,47,48,49,50,51,52,53,54,55};
tip_text = {
    "敌人的血量和内力.",
    "主角的血量和内力.血量变空时,战斗失败.",
    "敌人的时间槽.槽满时,敌人即开始发动攻击.",
    ...
};
```

`battle_tip` 是一个 `KYS2DrawNode`，里面放三项：

1. 提示框底板（`title` 组 id 45）；
2. 提示图标（`title` 组 id 46-55）；
3. 提示文字（红色）。

`dealEvent` 每次点击切换到下一页，第 10 页后隐藏提示并 `setExit(true)`。

### 10.2 `KYS2BattleScene`：主战斗

#### 节点组成

构造 `KYS2BattleScene` 时按固定顺序创建子节点（`src/KYS2BattleScene.cpp:22-178`）：

```text
childs_[0] : 当前武功集合（quan_set / zhang_set / zhi_set / jian_set / nei_set / item_set）
childs_[1] : 拳类别选择按钮
childs_[2] : 掌类别选择按钮
childs_[3] : 指类别选择按钮
childs_[4] : 剑类别选择按钮
childs_[5] : 内功类别选择按钮
childs_[6] : 道具类别选择按钮
childs_[7] : attack_button
childs_[8] : exit_button
childs_[9] : prop_button
childs_[10]: ui_prop
childs_[11]: di_qicao（敌方气槽）
childs_[12]: role_qicao（玩家气槽）
childs_[13]: enemy（敌人）
childs_[14]: battle_role（玩家角色）
childs_[15]: role_effect（玩家特效）
```

构造顺序：

```cpp
quan_set = std::make_shared<KYS2MagicSet>(0);
addChild(quan_set);                 // 0

for (int i = 0; i < 5; i++)
{
    auto button = std::make_shared<KYS2MagicSelectButton>();
    ...
    addChild(button);               // 1..5
}
auto button = ...; addChild(button); // 6 道具类别
attack_button = ...; addChild(...); // 7
exit_button = ...; addChild(...);   // 8
prop_button = ...; addChild(...);   // 9
ui_prop = ...; addChild(...);       // 10
di_qicao = ...; addChild(...);      // 11
role_qicao = ...; addChild(...);    // 12
enemy = ...; addChild(...);         // 13
battle_role = ...; addChild(...);   // 14
role_effect = ...; addChild(...);   // 15
```

这些索引在 `dealEvent` 里被硬编码使用。

战斗数值的初始值也是硬编码的：

```cpp
d_sm = 250;  d_sm0 = d_sm;   // 敌方生命/当前生命
d_nl = 50;   d_nl0 = d_nl;   // 敌方内力/当前内力
d_sf = 15;                    // 敌方气槽速度参数
d_shanghai3 = 35;             // 敌方基础伤害
```

`after_battle` 不在 `childs_` 中，它是在胜负分支里单独 `run()` 的模态覆盖层：

```cpp
after_battle = std::make_shared<KYS2AfterBattle>();   // 只创建
...
after_battle->setPosition(120, 140);
after_battle->setType(0);      // 0 胜利，1 失败
after_battle->run();           // 加入 root_，播放图片，点击退出
```

#### 胜负判断与结算

`dealEvent` 开头（`src/KYS2BattleScene.cpp:299-355`）：

```cpp
auto role = Save::getInstance()->getKYS2Role(0);
if (role->S_M0 <= 0)         // 玩家生命为 0
{
    role->S_M0 = 1;
    setBattleState(2);       // ENEMY_WIN
    ...
    after_battle->setPosition(120, 140);
    after_battle->setType(1);
    after_battle->run();
    setExit(true);
    return;
}
else if (d_sm0 <= 0)         // 敌人生命为 0
{
    setBattleState(3);       // 源码如此；应为 1 (ROLE_WIN)，见 12.1
    ...
    after_battle->setType(0);
    after_battle->run();
    setExit(true);
    return;
}
```

`KYS2AfterBattle` 只是一个图片层：

```cpp
if (type == 0) TextureManager::renderTexture("battlescene", 9, x_, y_);
else           TextureManager::renderTexture("battlescene", 10, x_, y_);
```

#### 气槽驱动

`updateByQicao()`（`src/KYS2BattleScene.cpp:488-502`）：

```cpp
int qicao_level = role_qicao->getQicaoLevel();

quan_set->UpdatebyQicao(qicao_level);
zhang_set->UpdatebyQicao(qicao_level);
zhi_set->UpdatebyQicao(qicao_level);
jian_set->UpdatebyQicao(qicao_level);
nei_set->UpdatebyQicao(qicao_level);
item_set->UpdatebyQicao(qicao_level);

attack_button->setbyQicao(qicao_level);
exit_button->setbyQicao(qicao_level);
```

玩家每次点击攻击/招式后，气槽重置，重新积累；气槽等级决定哪些按钮可用。

#### 招式/道具切换

`processSwitch(a_child, bs_child)`（`src/KYS2BattleScene.cpp:448-486`）：

```cpp
if (a_child-1 == bs_child) return;

magic_select_button_arr[bs_child]->setButtonState(0);
magic_select_button_arr[a_child - 1]->setButtonState(1);

if (a_child == 1) { bs_active_child = 0; childs_[0] = quan_set; }
else if (a_child == 2) { bs_active_child = 1; childs_[0] = zhang_set; }
...
else if (a_child == 6) { bs_active_child = 5; childs_[0] = item_set; }
```

这里再次使用了“`childs_[0]` 是当前招式集合槽位”的技巧。

#### 招式发动

`processMagic(type, select)`（`src/KYS2BattleScene.cpp:420-440`）当前只接入了“拳法第一招”的资源与分支：

```cpp
if (type == 0 && select == 0)
{
    role_effect->setid(6*type+select);
    role_effect->setEffectRunState(1);
    role_qicao->setQicaoState(0);
    battle_role->setEnemyState(2);
    battle_role->setNowFrame(0);
}
```

也就是“拳法第一招”的完整流程。需要区分：**战斗系统框架已经完成**；当前只接入了这一招的招式/特效资源与分支，其他招式/道具属于“内容未铺开”，不是“系统未实现”。`processItem` 目前只重置气槽，同样是等待道具效果接入的位置。

#### 伤害公式

`get_role_attack_shanhai()`（`src/KYS2BattleScene.cpp:509-531`）：

```cpp
int total_ld = role->L_D0 + role->BQL_D;
int extra_add = 0;
switch (bs_active_child)
{
case 0: case 1: case 2: case 4:
    extra_add = role->Q_Z; break;
case 3:
    extra_add = role->Y_J; break;
}
return (total_ld + extra_add) * 5;
```

- 力道 `L_D0 + BQL_D` 是基础；
- 拳/掌/指/内加拳掌 `Q_Z`；
- 剑加御剑 `Y_J`；
- 乘以 5 得到伤害。

`get_role_magic_shanhai(id)` 目前直接返回 `1200`，是占位实现。

#### 战斗状态机

```mermaid
stateDiagram-v2
    [*] --> NORMAL
    NORMAL --> ROLE_WIN: d_sm0 <= 0
    NORMAL --> ENEMY_WIN: role->S_M0 <= 0
    ROLE_WIN --> [*]: after_battle(type=0) + setExit
    ENEMY_WIN --> [*]: after_battle(type=1) + setExit
```

### 10.3 `KYS2Enemy`：敌人/玩家角色的动画状态机

状态枚举（`src/KYS2Enemy.h:20-27`）：

```cpp
enum STATE_ENEMY
{
    WAIT,
    NORMAL_ATTACK,
    MAGIC_ATTACK,
    DEAD
};
enum STATE_ENEMY_IF_RUN
{
    STOP,
    RUNNING
};
```

`updateState()`（`src/KYS2Enemy.cpp:108-187`）：

```text
WAIT:
  帧循环 0..wait_frame
  如果 type_ == 0（敌人）且敌方气槽满：
      随机 0..9
      i > 6 且有 magic_frame → MAGIC_ATTACK
      否则 → NORMAL_ATTACK

NORMAL_ATTACK:
  到 shanghai_start_frame 时显示伤害数字
  到 attack_frame 时回到 WAIT，并重置对应气槽

MAGIC_ATTACK:
  到 magic_frame 时回到 WAIT

DEAD:
  到 dead_frame 时停在最后一帧
```

`computeID()` 根据状态选择起始帧：

```cpp
if (enemy_state == WAIT)          id_result = now_frame / delay + wait_start_id;
else if (enemy_state == NORMAL_ATTACK) id_result = now_frame / delay + attack_start_id;
else if (enemy_state == MAGIC_ATTACK)  id_result = now_frame / delay + magic_start_id;
else if (enemy_state == DEAD)          id_result = now_frame / delay + dead_start_id;
```

`setEachCond(x1,y1,x2,y2,x3,y3,x4,y4)` 一次性设置四组“起始帧 + 帧数”。

```mermaid
stateDiagram-v2
    [*] --> WAIT
    WAIT --> NORMAL_ATTACK: 气槽满 + 随机判定
    WAIT --> MAGIC_ATTACK: 气槽满 + 随机判定 + 有法术帧
    NORMAL_ATTACK --> WAIT: 攻击帧结束
    MAGIC_ATTACK --> WAIT: 法术帧结束
    WAIT --> DEAD: 生命归零
    NORMAL_ATTACK --> DEAD: 生命归零
    MAGIC_ATTACK --> DEAD: 生命归零
    DEAD --> DEAD: 停在最后一帧
```

### 10.4 `KYS2Effect`：玩家武功特效

`KYS2Effect` 与 `KYS2Enemy` 相似，但负责“特效 + 武功名 + 伤害数字”：

- `setid(i)`：`path = "battlescene/effect/effect%03d"`；
- `setTotalFrame(f)`：总帧数 = `f * delay`；
- `setEffectRunState(1)`：开始播放；
- `updateState()`：到 `shanghai_start_frame` 显示伤害数字；到 `total_frame` 停止并重置气槽。

```cpp
if (now_frame == shanghai_start_frame)
{
    shanhai_text->setVisible(true);
    if (type_ == 0) shanhai_text->setshanhai(battle_scene_->get_shanhai());
    else shanhai_text->setshanhai(battle_scene_->get_role_magic_shanhai(id));
    shanhai_text->setType(1);
    shanhai_text->setFrame(shanghai_total_frame);
}
if (now_frame >= total_frame)
{
    effect_run_state = STOP;
    now_frame = 0;
    if (type_ == 0) battle_scene_->di_qicao->reset();
    else battle_scene_->role_qicao->reset();
    return;
}
now_frame++;
```

### 10.5 `KYS2Qicao` / `KYS2RoleQicao`：气槽

`KYS2Qicao`（敌方）每帧推进：

```cpp
qicao_now_frame += 1;
qicao_now_w = qicao_max_w * qicao_now_frame / qicao_total_frame;
qicao_pro = 100 * qicao_now_frame / qicao_total_frame;
if (qicao_now_w >= qicao_max_w)
{
    qicao_now_w = qicao_max_w;
    qicao_now_frame = 0;
    qicao_state = STOP;
    qicao_pro = 100;
}
```

`setbySF(sf)` 根据传入的 `sf` 参数决定总帧数：

| `sf` 范围 | 总帧数 |
|---|---|
| 0-30 | 100 × delay |
| 31-65 | 80 × delay |
| 66-75 | 75 × delay |
| 76-90 | 51 × delay |
| 91-96 | 34 × delay |
| 97-100 | 18 × delay |

在 `KYS2BattleScene` 构造时，敌方气槽传的是 `d_sf`（默认 15），玩家气槽传的是 `role->S_F`：

```cpp
di_qicao->setbySF(d_sf);
...
role_qicao->setbySF(role->S_F);
```

`getQicaoLevel()` 对敌方只返回 0 或 1（满/未满）：

```cpp
return qicao_now_w >= qicao_max_w ? 1 : 0;
```

`KYS2RoleQicao` 重写了 `setbySF` 和 `getQicaoLevel`：

- 总帧数分 5 档（150/110/95/60/45 × delay）；
- 等级按 `qicao_pro` 分成 0-6 级：

| `qicao_pro` | 等级 |
|---|---|
| <16 | 0 |
| <32 | 1 |
| <48 | 2 |
| <64 | 3 |
| <80 | 4 |
| <99 | 5 |
| 其他 | 6 |

玩家的招式按钮根据这个等级判断是否可用。

### 10.6 `KYS2BattleSceneTBG`：演出型战斗

`KYS2BattleSceneTBG` 是一个“背景帧 + 角色帧”的状态机：

```cpp
enum BattleTBG_STATE
{
    ROLE_START,
    TBG_KFDF,
    TBG_EXIT,
    ROLE_EXIT
};
```

- `updateRoleFrame()`：根据状态推进角色帧；
- `updateTBGFrame()`：推进背景/特效帧；
- `draw()`：画 `battle_ins` 背景 + `battle_tbg` 组的两层帧；
- `dealEvent()`：等 3 帧后触发事件 65，然后 `setExit(true)`。

它主要被事件里的 `BattleTBG()` 调用，用于播放一段脚本化战斗演出，而不是完整的战斗系统。

### 10.7 战斗节点结构图

```mermaid
flowchart TB
    BS["KYS2BattleScene"]
    BS --> Slot0["childs[0]<br/>当前武功集合"]
    BS --> Tabs["childs[1..6]<br/>拳/掌/指/剑/内/道具 类别按钮"]
    BS --> Atk["childs[7]<br/>KYS2AttackButton"]
    BS --> Exit["childs[8]<br/>KYS2ExitButton"]
    BS --> Prop["childs[9]<br/>属性按钮"]
    BS --> PropUI["childs[10]<br/>KYS2UIRoleProp"]
    BS --> DQ["childs[11]<br/>KYS2Qicao 敌方气槽"]
    BS --> RQ["childs[12]<br/>KYS2RoleQicao 玩家气槽"]
    BS --> Enemy["childs[13]<br/>KYS2Enemy 敌人"]
    BS --> Role["childs[14]<br/>KYS2Enemy 玩家角色"]
    BS --> Effect["childs[15]<br/>KYS2Effect 玩家特效"]

    Slot0 --> MagicSet["KYS2MagicSet / KYS2ItemSet"]
    MagicSet --> MagicButtons["KYS2MagicButton × 6"]
    Effect --> Shanhai["KYS2BattleShanhaiText"]
    Effect --> MagicName["KYS2MagicName"]
    Enemy --> Shanhai2["KYS2BattleShanhaiText"]
```

### 10.8 一次普通攻击的完整链路

```mermaid
sequenceDiagram
    participant Player as 玩家点击
    participant BS as KYS2BattleScene
    participant MS as KYS2MagicSet
    participant MB as KYS2MagicButton
    participant RQ as KYS2RoleQicao
    participant BR as KYS2Enemy(玩家)
    participant EF as KYS2Effect
    participant ST as KYS2BattleShanhaiText
    participant EN as KYS2Enemy(敌人)

    Player->>BS: 点击攻击按钮
    BS->>BS: active_child_ 判断
    BS->>BR: setEnemyState(NORMAL_ATTACK)
    BR->>RQ: 播放攻击动画
    BR->>ST: 到伤害帧显示伤害数字
    ST->>EN: 扣除生命（由 battle_scene 逻辑）
    BR->>RQ: 攻击结束，重置气槽
    BS->>BS: 检查 d_sm0 <= 0
    alt 敌人死亡
        BS->>BS: after_battle(type=0) + setExit
    end
```

> 注意：当前 `processMagic` 只接入了“拳法第一招”的资源与分支；战斗系统本身是完整的，其余招式/道具是内容资源尚未铺开。

---

## 11. 关键代码细节与设计手法

这一节把散落在各文件里的“写法”集中起来，方便你回看自己当初的设计意图。

### 11.1 “槽位 0”模式：用固定 child 索引保存当前面板

这是 KYS2 UI 里最重要的设计手法，出现在三处：

| 容器 | 槽位 0 | 固定索引 1..N |
|---|---|---|
| `KYS2UI` | 当前功能面板（属性/武功/物品/内功/存档/退出） | 6 个页签按钮 |
| `KYS2UI_Item` | 当前子面板（装备/丹药/剧情） | 3 个子页签 + 取消 |
| `KYS2BattleScene` | 当前武功集合（拳/掌/指/剑/内/道具） | 类别按钮、攻击/逃跑/属性按钮等 |

以 `KYS2UI` 为例：

```cpp
property_ui = std::make_shared<KYS2UIRoleProp>(...);
property_ui->setVisible(false);
addChild(property_ui);          // childs_[0]

magic_ui = std::make_shared<KYS2UIMagic>(...);
magic_ui->setVisible(false);
// 不 addChild

auto property_button = std::make_shared<KYS2Button>(...);
addChild(property_button);      // childs_[1]
...
```

切换：

```cpp
if (getChild(2)->state_ == NodePress)
{
    magic_ui->setVisible(true);
    magic_ui->forceActiveChild(0);
    childs_[0] = magic_ui;
}
```

优点：

- 页签按钮的索引永远是 1..6，`active_child_` 的含义稳定；
- 不需要 `removeChild` + `addChild`，不会打乱其他索引；
- 面板由成员 `shared_ptr` 持有，不在 `childs_` 里也不会销毁。

代价：

- `childs_` 不再只是“所有子节点”，而是“当前面板 + 固定控件”的混合结构；
- 不活跃的面板不参与父节点的 `setPosition` 递归，位置是绝对坐标；
- 任何新增子节点都必须避开这些固定索引。

### 11.2 平行数组：`MSButton_arr`、`button_arr`、`magic_select_button_arr`

很多地方用“业务对象数组”与 `childs_` 一一对应：

```cpp
// KYS2MainScene
std::vector<std::shared_ptr<KYS2MSButton>> MSButton_arr;
...
addChild(HengShanButton);
MSButton_arr.push_back(HengShanButton);
```

```cpp
// KYS2SubScene
std::vector<std::shared_ptr<KYS2SSButton>> button_arr;
...
button_arr.push_back(button);
addChild(button);
```

```cpp
// KYS2BattleScene
std::vector<std::shared_ptr<KYS2MagicSelectButton>> magic_select_button_arr;
...
magic_select_button_arr.push_back(button);
addChild(button);
```

这样 `active_child_` 既可以直接索引 `childs_`，也可以索引业务数组：

```cpp
int event_id = MSButton_arr[active_child_]->getEvent();
```

前提是 **两个数组的 push 顺序完全一致**。一旦有人在中间插入 `addChild`，索引就会错位。

### 11.3 通过成员地址 + 偏移访问连续字段

`KYS2Event::getRoleProp` / `setRoleProp`：

```cpp
int KYS2Event::getRoleProp(int offset)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* now_p = (int*)(((char*)&role->ID) + offset);
    return *now_p;
}

void KYS2Event::setRoleProp(int offset, int v)
{
    auto role = Save::getInstance()->getKYS2Role(0);
    int* now_p = (int*)(((char*)&role->ID) + offset);
    *now_p = v;
}
```

`KYS2MagicSet` 用同样的方式批量读取武功等级：

```cpp
switch (type_)
{
case 0: p_first_lv = &role->lv_xingyi; break;
case 1: p_first_lv = &role->lv_tiezhang; break;
case 2: p_first_lv = &role->lv_tanzhi; break;
case 3: p_first_lv = &role->lv_wuyue; break;
case 4: p_first_lv = &role->lv_jinzhong; break;
}

for (int j = 0; j < 6; j++)
{
    lv_button = *(p_first_lv + 2*j);   // 每个武功占 2 个 int：level, exp
}
```

`KYS2UINeigong`、`KYS2UIDan`、`KYS2UIEquip`、`KYS2UIPlot` 也都用这种方式：

```cpp
int* neigong_item1 = &role->lv_tnxf;
for (int i = 0; i < NUM_ITEM_Neigong; i++)
    lv_neigong_item[i] = *(neigong_item1 + i);

int* dan_item1 = &role->no_jcy;
for (int i = 0; i < NUM_ITEM_DAN; i++)
    no_dan_item[i] = *(dan_item1 + i);

int* equip_item1 = &role->no_tj;
for (int i = 0; i < NUM_ITEM_EQUIP; i++)
    no_equip_item[i] = *(equip_item1 + i);
```

优点：

- 数据字段在结构体里连续排列，可以用一个起始指针 + 索引访问；
- 不需要为每个字段写访问器；
- 适合“同一类数据批量处理”的场景。

代价：

- 完全依赖结构体字段顺序和 `int` 大小；
- 插入/删除字段会破坏所有偏移；
- 没有类型检查，容易越界；
- 不同字段之间如果有 `char[]` 或非 `int` 成员，指针推进会错位。

### 11.4 事件绘制层：`KYS2DrawNode` 的 `Info` 数组

`KYS2DrawNode` 把所有可绘制元素放进一个 `std::vector<Info>`：

```cpp
struct Info
{
    int type = 0;
    int x = 0, y = 0;
    std::string text;
    int num = 0;
    int alpha = 255;
    int need_white = 0;
    int alpha1 = 255;
    int font_size = 20;
    int text_w = 0, text_h = 0;
    BP_Color color = {255,255,255,255};
    std::string path = "";
};
std::vector<Info> Infos;
```

事件指令 `instruct_79..84` 分别对应：

- `addDrawNodeInfo`：`Infos.push_back`
- `delDrawNodeInfo`：`Infos.erase`
- `clearDrawNodeInfo`：`Infos.clear`
- `deadDrawNodeInfo`：闪烁 + 半透明 + 删除
- `ChangeDrawNodeInfoAV`：逐帧改纹理 id
- `DelayFrame`：`drawAndPresent`

这是一种“用数据描述场景”的轻量方案，不需要为每个特效/立绘建类。

### 11.5 动画循环：`drawAndPresent(delay, lambda)`

`RunNode::drawAndPresent` 是 KYS2 里大量短动画的基础：

```cpp
int RunNode::drawAndPresent(int times, std::function<void(void*)> func, void* data)
```

典型用法（`KYS2TittleScene`、`KYS2UIRestart`、`KYS2DrawNode`）：

```cpp
for (int i = 0; i < total_frame; i++)
{
    auto animation = [&](void*) -> void
    {
        Infos[num].num = start_frame + i;
    };
    drawAndPresent(delay, animation);
}
```

每次调用：

1. 执行 `func(data)`，修改当前帧状态；
2. 重绘整个 `root_`；
3. `present()`；
4. 延时 `delay`。

优点：不用自己写渲染循环；缺点：每帧都会重绘整棵树，嵌套动画多时性能一般。

### 11.6 `full_window_` 与场景层叠

`RunNode::drawAll()` 从“最后一个 `full_window_` 节点”开始画：

```cpp
int begin_base = 0;
for (int i = 0; i < root_.size(); i++)
{
    root_[i]->backRun();
    if (root_[i]->full_window_) begin_base = i;
}
for (int i = begin_base; i < root_.size(); i++)
    root_[i]->drawSelfChilds();
```

KYS2 中设置 `full_window_ = 1` 的类：

- `KYS2TittleScene`
- `KYS2RandomRoleScene`
- `KYS2MainScene`
- `KYS2SubScene`
- `KYS2BattleSceneIns`
- `KYS2BattleScene`
- `KYS2BattleSceneTBG`
- `KYS2UIRestart`

`KYS2IntrodScene` 没有显式设置 `full_window_`，它是叠加在其他场景之上的普通节点。

作用：全屏场景会遮住它下面的旧场景，节省绘制；对话框/菜单等非全屏节点则叠加在顶层。

### 11.7 场景单例与临时对象

KYS2 中同时存在两种对象管理方式：

**单例复用**：

- `KYS2Event::getInstance()`
- `KYS2Script::getInstance()`
- `KYS2MainScene::getInstance()`
- `Save::getInstance()`

**每次创建临时对象**：

- `KYS2SubScene`：每次进入子场景 `make_shared`
- `KYS2BattleScene` / `KYS2BattleSceneTBG`：每次战斗 `make_shared`
- `KYS2Shop`：每次商店 `make_shared`
- `KYS2Tip` / `KYS2TalkMenu`：事件里复用单例成员

这种混合方式导致：

- 全局 UI（对话、菜单、提示）复用，避免重复创建；
- 场景/战斗临时创建，`run()` 结束后由 `shared_ptr` 释放；
- `KYS2MainScene` 是单例，但 `KYS2SubScene` 是临时对象。

### 11.8 数据驱动与硬编码的混合

KYS2 有两类数据来源：

1. **数据驱动**：`KYS2_SubMapInfo` 的按钮数组、`KYS2_Shop` 的商品、`KYS2_Role` 的属性；
2. **硬编码**：`game_data.h` 里的坐标/事件 id、`KYS2UIDan/Equip/Neigong/Plot` 里的物品/内功名字、`KYS2Shop::buyProcess1` 里的购买分支。

例如子场景按钮是数据驱动的：

```cpp
for (int i = 0; i < button_num; i++)
{
    auto button = std::make_shared<KYS2SSButton>("title",
        submap_info_->tex_x[i], submap_info_->tex_y[i], ...,
        submap_info_->trigger_event[i], submap_info_->head_id[i]);
    addChild(button);
}
```

而商店购买是硬编码的：

```cpp
if (id == 0) { if (role->no_tj == 1) ... else { role->no_tj = 1; role->Y_Z -= price; } }
else if (id == 1) { ... role->no_by = 1; ... }
...
```

这说明 KYS2 还处在“数据驱动框架 + 手写业务分支”的过渡阶段。

---

## 12. 代码风险与可改进点

以下问题是阅读代码时能直接看到的真实风险。需要强调：**主流程已经跑通，并不等于这些风险不存在**——它们可能是当前流程未触发的潜在问题，可能是只在特定输入/特定存档下出现，也可能是“能跑但语义不对”。建议按“代码层面确认 + 运行复现”两步处理。

### 12.1 `KYS2BattleScene` 的胜利状态值越界

`KYS2BattleScene.h`：

```cpp
enum BATTLE_STATE
{
    NORMAL,     // 0
    ROLE_WIN,   // 1
    ENEMY_WIN   // 2
};
```

但 `KYS2BattleScene.cpp:334`：

```cpp
setBattleState(3); // 战斗胜利
```

`setBattleState` 只是 `static_cast<BATTLE_STATE>(s)`，于是 `s_` 变成了枚举范围外的值 3。玩家失败分支用的是 `setBattleState(2)`（`ENEMY_WIN`），是正确的。胜利应该用 `setBattleState(1)`（`ROLE_WIN`）。

### 12.2 `KYS2UISave::draw()` 每帧读文件/开数据库

`KYS2UISave::draw()` 每帧调用 `getSaveInfo()`：

```cpp
void KYS2UISave::draw()
{
    ...
    getSaveInfo();   // 每个绘制帧都检查 3 个文件 + 打开 DB 读角色
    ...
}
```

`getSaveInfo()` 内部：

```cpp
ifExist1 = filefunc::fileExist(filename);
if (ifExist1) save->getLvMenpai(0, &lv1, &menpai1);
```

`getLvMenpai` 会 `sqlite3_open` 并 `LoadDBKYS2RoleSave`。每帧 3 次文件检查 + 最多 3 次数据库打开，性能很差。应该在构造/进入时读一次，存档变化时刷新。

### 12.3 `KYS2UISave::ifFileExist` 缺少默认返回

```cpp
bool ifFileExist(int i)
{
    if (i == 1) return ifExist1;
    if (i == 2) return ifExist2;
    if (i == 3) return ifExist3;
}
```

当 `i` 不在 1..3 时，函数没有 `return`，是未定义行为。应加 `return false;`。

### 12.4 `KYS2InputBox` 的 UTF-8 字符计数 bug

前面已经说明：

```cpp
if (uint8_t(a)) { index += 3; }
else            { index += 1; }
```

`uint8_t(a)` 对 ASCII 也为真，导致 ASCII 被当成 3 字节。正确应按最高位判断：

```cpp
if (uint8_t(a) >= 0x80) index += 3;
else                   index += 1;
```

并且更稳妥的做法是按 UTF-8 首字节判断长度（1/2/3/4 字节），而不是固定 3 字节。

### 12.5 `KYS2Script` 对整段 Lua 源码做 `::tolower`

```cpp
std::transform(content.begin(), content.end(), content.begin(), ::tolower);
```

风险：

- `char` 可能是有符号的，中文 UTF-8/GBK 字节 >127 时传给 `::tolower` 是未定义行为；
- 如果脚本字符串字面量里包含中文，可能被改写；
- 注释被改坏通常无害，但字符串被改坏会影响剧情文本。

更安全的做法是只对 ASCII 做小写：

```cpp
std::transform(content.begin(), content.end(), content.begin(),
    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
```

或者约定脚本函数名全小写，根本不做整段转换。

### 12.6 `rModifier` 的 `memcpy` 没有长度检查

```cpp
std::string str = lua_tostring(L, 3);
memset(p, 0, info.length);
memcpy(p, str.c_str(), str.size());
```

如果 Lua 传入的字符串长度大于 `info.length`，会越界写。应：

```cpp
size_t n = std::min(str.size(), info.length);
memcpy(p, str.c_str(), n);
```

并且保证最后一个字节是 `\0`。

### 12.6b `KYS2UISave` 三个存档都读了 0 号档

`KYS2UISave::getSaveInfo()` 里：

```cpp
ifExist1 = filefunc::fileExist(GameUtil::PATH() + "save/0.db");
if (ifExist1) save->getLvMenpai(0, &lv1, &menpai1);

ifExist2 = filefunc::fileExist(GameUtil::PATH() + "save/1.db");
if (ifExist2) save->getLvMenpai(0, &lv2, &menpai2);   // 仍然是 0

ifExist3 = filefunc::fileExist(GameUtil::PATH() + "save/2.db");
if (ifExist3) save->getLvMenpai(0, &lv3, &menpai3);   // 仍然是 0
```

三个记录按钮显示的等级/门派都会来自 0 号存档。第二个参数应该分别是 0、1、2。

### 12.7 固定 child 索引的脆弱性

`KYS2UI::dealEvent` 直接使用 `getChild(1)` ~ `getChild(6)`；`KYS2BattleScene::dealEvent` 直接使用 `childs_[0]`、`active_child_ == 7/8/9`；`KYS2SubScene` 假设 `KYS2UI` 是最后一个 child。

只要有人在中间插入一个 child，所有索引都会错位。建议：

- 用成员变量保存关键按钮指针，而不是用索引；
- 或者定义 `enum ChildIndex`，把所有索引集中管理；
- 或者用 `tag_`/名称查找，而不是位置。

### 12.8 面板的位置不随父节点移动

`KYS2UI` 的非活跃面板没有 `addChild`，因此：

- `KYS2UI::setPosition(x, y)` 只会移动 `childs_` 里的节点；
- 不活跃面板（`magic_ui`、`item_ui` 等）不在 `childs_` 中，不会被移动；
- 当它们被激活并放入 `childs_[0]` 时，坐标仍然是构造时的绝对坐标。

当前 `KYS2UI` 的位置是 `(-1, 0)`，且面板坐标本来就是绝对坐标，所以问题不明显；但如果以后把 `KYS2UI` 放到别的坐标，非活跃面板会错位。

### 12.9 `KYS2UIRoleProp` 忽略构造参数

```cpp
KYS2UIRoleProp::KYS2UIRoleProp(int pos_x, int pos_y) : KYS2UIRoleProp()
{
}
```

`pos_x/pos_y` 没有使用，面板位置完全由 `game_data.h` 常量决定。其他面板（UIMagic、UI_Item、UINeigong、UISave、UICancel）都调用了 `setPosition(pos_x, pos_y)`，唯独 UIRoleProp 没有，属于不一致。

### 12.10 `KYS2Shop` 的业务逻辑硬编码

`buyProcess1` 用 `if (id == 0) ... else if (id == 1) ...` 处理每个商品：

- 商品 id 与 `kys2Shop` 数组顺序强耦合；
- 每个商品对应一个 `no_*` 标志；
- 没有统一的“加物品/加属性”逻辑；
- 部分商品只置标志，不进入背包。

这会让新增商品变得很麻烦。建议把商品效果也做成数据（例如 `KYS2_Item` 的 type/属性字段），由统一函数处理。

### 12.11 `KYS2MagicSet` 依赖 `Save::kkk` / `Save::hhh`

```cpp
if (type_ == 0 && j == 5)      lv_button = save->kkk;
else if (type_ == 2 && j == 4) lv_button = save->hhh;
else                           lv_button = *(p_first_lv + 2*j);
```

`kkk`、`hhh` 是 `Save::BaseInfo` 里的全局字段（“绝招等级”“九阴等级”等），不是 `KYS2_Role` 的成员。这种跨结构访问让战斗逻辑与全局存档耦合，后续重构时容易遗漏。

### 12.12 `KYS2AfterBattle` 的结算表现是图片层

```cpp
if (type == 0) renderTexture("battlescene", 9, x_, y_);
else           renderTexture("battlescene", 10, x_, y_);
```

战斗胜利/失败后显示一张结算图，点击退出。如果设计目标就是“图片结算”，这不是缺陷；如果后续需要经验、掉落、升级文字，则是在这个节点上继续加内容，而不是重做战斗系统。

### 12.13 战斗内容接入未完成，不是战斗系统未完成

需要把“系统”和“内容”分开：

- **战斗系统已完成并跑通**：气槽推进、招式/道具栏切换、敌人/角色动画、伤害数字、胜负判定、结算流程都能走完一场完整战斗；
- **当前只接入了一场战斗/一套招式资源**：`processMagic` 目前只接入了“拳法第一招”的分支与特效；
- `processItem` 目前只重置气槽，是等待道具效果接入的位置；
- `get_role_magic_shanhai` 返回常量 1200，属于当前招式的数值/资源占位，不代表系统只能算固定伤害；
- `KYS2Enemy` 的敌人 AI 是“气槽满 + 随机”的简化策略，属于设计选择，不是未完成；
- `KYS2BattleScene::dealEvent` 中攻击/逃跑/属性按钮的空分支，应按“对应内容尚未接入”理解。

所以更准确的说法是：

> **战斗系统框架已经完整；目前缺的是招式、道具、内功等内容的铺开和数值配置。** 把内容未接入误判成系统未完成，会低估现有代码的完成度。

### 12.14 字符串/编码假设

KYS2 代码里大量使用：

```cpp
if (uint8_t(content.at(j)) > 128) j += 3;
```

假设“中文 UTF-8 一定是 3 字节”。这对基本汉字成立，但对 emoji、部分生僻字（4 字节）不成立。涉及 `KYS2Talk`、`KYS2TalkMenuTip`、`KYS2InputBox` 等多处。

### 12.15 事件重入与共享 UI

`KYS2Event` 的 `talk_box_`、`kys2_menu_`、`kys2_tip_` 是单例成员。如果事件 A 调用事件 B（例如事件里触发战斗，战斗里又触发事件），B 会复用同一个 `talk_box_`，可能把 A 的对话状态覆盖。

当前代码里事件调用大多是“顺序”的，尚未出现复杂重入；但 `callKYS2Event` 没有重入保护，未来需要注意。

### 12.16 `strncpy` 的截断与结尾

`KYS2Event::setMenPai` / `setChenhao`：

```cpp
strncpy(role->MenPai, s.c_str(), 14);   // MenPai[15]
strncpy(role->Chenhao, s.c_str(), 19);  // Chenhao[20]
```

如果源字符串长度 >= 14/19，目标不会自动补 `\0`。应手动：

```cpp
role->MenPai[14] = '\0';
role->Chenhao[19] = '\0';
```

`KYS2RandomRoleScene` 写 `Name1[10]`、`Name2[10]`、`Name[20]` 也有同样问题。

### 12.17 `KYS2TittleScene::paper_tex` 空指针风险

```cpp
paper_tex = TextureManager::getInstance()->getTexture("titlescene", paper_id);
paper_tex->load();
```

没有检查 `paper_tex` 是否为 `nullptr`。如果资源缺失，会崩溃。建议加判空。

### 12.18 魔法数字与坐标

`game_data.h` 里有大量坐标常量（`MS_*`、`SS_UI_*`），这是数据驱动 UI 的常见做法，但：

- 坐标与资源尺寸强耦合；
- 换分辨率/换素材时需要大量调整；
- 没有统一的布局系统。

---

## 13. 如何扩展 KYS2

### 13.1 新增一个事件指令

以新增 `SetRoleHP(int hp)` 为例：

1. 在 `KYS2Event.h` 声明：

   ```cpp
   void SetRoleHP(int hp);
   ```

2. 在 `KYS2Event.cpp` 实现：

   ```cpp
   void KYS2Event::SetRoleHP(int hp)
   {
       auto role = Save::getInstance()->getKYS2Role(0);
       role->S_M0 = hp;
   }
   ```

3. 在 `KYS2EventMacro.h` 加别名：

   ```cpp
   #define instruct_104 SetRoleHP
   ```

4. 在 `KYS2Script.cpp` 注册：

   ```cpp
   REGISTER_INSTRUCT(SetRoleHP);
   REGISTER_INSTRUCT(instruct_104);
   ```

5. 在 Lua 脚本里使用：

   ```lua
   instruct_104(100)
   ```

如果参数包含 `std::string`，不能使用 `REGISTER_INSTRUCT` 宏，需要像 `newtalk` 那样手写 lambda。

### 13.2 新增一个子场景

1. 在 `game_data.cpp` 的 `kys2SubMapInfo` 里加一条数据；
2. 或者直接在数据库里插入对应表行；
3. 确保 `buttonCount <= 8`；
4. 设置 `enter_event`、`hasUI`、按钮的纹理/文字/事件 id；
5. 在 `KYS2MainScene` 增加一个地点按钮，或通过事件 `JumpIntoAnotherSubScene(id)` 进入。

### 13.3 新增一个 UI 面板

以“称号面板”为例：

1. 新建 `KYS2UITitle : public RunNode`；
2. 在 `KYS2UI` 里加成员：

   ```cpp
   std::shared_ptr<KYS2UITitle> title_ui;
   ```

3. 构造时创建并 `setVisible(false)`；
4. 加一个页签按钮，放在固定索引；
5. 在 `dealEvent` 里：

   ```cpp
   title_ui->setVisible(true);
   childs_[0] = title_ui;
   ```

6. 注意不要改变现有页签按钮的索引。

### 13.4 新增一个战斗招式

1. 在 `KYS2MagicSet` 里增加一个 `KYS2MagicButton`；
2. 设置 `id`、`lv`、`need_qicao`、`need_mp`；
3. 在 `KYS2BattleScene::processMagic` 里增加分支；
4. 在 `KYS2Effect::setid` 里准备对应特效资源路径；
5. 在 `KYS2MagicName::setid` 里补武功名字；
6. 在 `KYS2BattleScene::get_role_magic_shanhai` 里补伤害计算。

### 13.5 新增一个存档字段

1. 在 `KYS2_RoleSave` 里加字段（注意放在结构体末尾，避免破坏旧偏移）；
2. 在 `NewSave.cpp` 的字段表里加 `BIND_FIELD_INT/TEXT`；
3. 更新 `InitDBFieldInfo`；
4. 旧存档需要迁移，否则 `LoadDB...` 读不到新列（代码里用 `info.col >= 0` 判断，缺失列会跳过）。

---

## 14. 总结

### 14.1 你实际写出来的架构

```text
                    ┌─────────────────────────────┐
                    │        KYS2TittleScene       │
                    │  新游戏 / 读档 / 介绍 / 退出  │
                    └──────────────┬──────────────┘
                                   │
              ┌────────────────────┼────────────────────┐
              ▼                    ▼                    ▼
   KYS2RandomRoleScene      KYS2UISave(type=1)    KYS2IntrodScene
              │                    │
              └──────────┬─────────┘
                         ▼
                  KYS2MainScene
                  （9 个地点按钮）
                         │
                         ▼
                  KYS2SubScene
        （KYS2_SubMapInfo 驱动按钮 + KYS2UI）
                         │
                         ▼
                  KYS2Event
          ┌──────────────┴──────────────┐
          ▼                             ▼
   KYS2Script（Lua）              kdef 二进制 fallback
          │
          ▼
   对话/菜单/场景控制/属性/战斗/绘制
          │
          ▼
   KYS2BattleScene / KYS2BattleSceneTBG
          │
          ▼
   KYS2Enemy / KYS2Effect / KYS2Qicao
   KYS2MagicSet / KYS2ItemSet / KYS2AfterBattle
```

### 14.2 设计上的优点

1. **数据驱动的子场景**
   - `KYS2_SubMapInfo` 把按钮数量、位置、纹理、文字、事件 id 全部数据化；
   - 新增场景不需要写新的 `Scene` 子类。

2. **事件与表现分离**
   - 事件层只负责“做什么”；
   - 对话/菜单/提示/战斗都是可复用的 UI 组件；
   - Lua 脚本让剧情逻辑可以热改。

3. **槽位式 UI**
   - `childs_[0]` 作为当前面板槽位，保持页签索引稳定；
   - 面板预创建、复用，减少运行时分配。

4. **战斗系统清晰**
   - 气槽、招式集、道具集、敌人/角色动画、伤害数字各自独立；
   - 状态机（WAIT/NORMAL_ATTACK/MAGIC_ATTACK/DEAD）容易扩展。

5. **复用旧引擎**
   - 不需要重写渲染、事件循环、资源管理；
   - KYS2 只关注内容层。

### 14.3 已验证主流程与未覆盖部分

需要区分“已经跑通的主流程”和“代码里未覆盖的分支/待接入的内容”：

- 已验证：新游戏、存档/读档、主场景、子场景、0-65 号事件脚本、一场完整战斗（战斗系统本身已跑通）；
- 未充分验证：不同招式/道具/内功、多个敌人、失败结算、长时间运行、异常存档。

需要区分“系统未完成”和“内容未接入”：

- **系统层**：场景、事件、Lua 绑定、战斗框架、UI 槽位、存档读写都已经跑通；
- **内容层**：当前只接入了一场战斗/一套招式资源，其他招式、道具、内功效果还等待铺开；
- `KYS2BattleScene` 的胜利状态值有越界 bug（属于代码问题，不是内容问题）；
- `KYS2Shop` 的购买逻辑硬编码；
- `KYS2InputBox` 的 UTF-8 字符计数有 bug；
- `KYS2UISave` 每帧读数据库、且三个存档都读 0 号档；
- 大量 `childs_` 索引硬编码；
- `KYS2Event` 的 `kdef` 二进制 fallback 只实现了少量新指令。

### 14.4 一句话评价

> 这是一套 **“旧引擎 + 新内容层”** 的 KYS2 重写：用 `KYS2_*` 数据结构和 Lua 事件脚本把剧情、场景、战斗、UI 串起来；用 `RunNode` 场景树复用旧引擎的渲染与事件循环；用“槽位 0”和固定 child 索引换取 UI 页签的稳定编号。**主流程已经实际跑通**（新游戏、存档/读档、0-65 号事件脚本、一场完整战斗），而且**战斗系统本身已经完成**；当前主要缺口是招式、道具、内功等内容的铺开，而不是核心系统缺失。剩下的工作更像“往已完成的框架里填内容”，而不是“把原型补成系统”。

---

## 附：KYS2 文件关系速查

```text
KYS2TittleScene
 ├── KYS2UISave (type=1)
 ├── KYS2IntrodScene
 ├── KYS2RandomRoleScene
 │    └── KYS2InputBox ×2
 └── KYS2MainScene
      └── KYS2SubScene
           ├── KYS2SSButton ×N
           ├── KYS2UI
           │    ├── KYS2UIRoleProp
           │    ├── KYS2UIMagic
           │    ├── KYS2UI_Item
           │    │    ├── KYS2UIEquip
           │    │    ├── KYS2UIDan
           │    │    └── KYS2UIPlot
           │    ├── KYS2UINeigong
           │    ├── KYS2UISave
           │    └── KYS2UICancel
           └── KYS2Event
                ├── KYS2Talk / KYS2TalkMenu / KYS2TalkMenuTip / KYS2Tip
                ├── KYS2DrawNode
                ├── KYS2Shop
                ├── KYS2BattleScene
                │    ├── KYS2MagicSelectButton ×6
                │    ├── KYS2MagicSet / KYS2ItemSet
                │    ├── KYS2AttackButton / KYS2ExitButton
                │    ├── KYS2Qicao / KYS2RoleQicao
                │    ├── KYS2Enemy ×2
                │    ├── KYS2Effect
                │    │    ├── KYS2MagicName
                │    │    └── KYS2BattleShanhaiText
                │    └── KYS2AfterBattle
                ├── KYS2BattleSceneIns
                └── KYS2BattleSceneTBG
```

