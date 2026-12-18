# my_kys-cpp 工程中的高级 C++ 语法详解

> 分析对象：`D:/aaa_pl/study/claude_code/my_project/my_kys-cpp`
> 工程性质：《金庸群侠传》的 C++ 复刻版，基于 SDL2，使用 Lua 作为事件脚本、sqlite3 存档、asio 联机、yaml-cpp 配置战斗特效。
> 语言标准：`src/kys.vcxproj` 中 `LanguageStandard` 为 `stdcpplatest`（VS2022 下即 C++20 及以上），因此工程里能看到 C++20 的“简写函数模板”等写法。
>
> 说明：工程中混有 UTF-8 与 GBK 编码的源文件（`src/` 与 `mod/` 都有），直接用 UTF-8 打开可能看到乱码注释；本文引用这些代码时会把原注释转写为可读中文，代码本身保持原样。为便于阅读，部分 YAML 键名摘录省略了 `u8` 前缀。

---

## 目录

1. [工程中的语法分布总览](#1-工程中的语法分布总览)
2. [类模板、函数模板与别名](#2-类模板函数模板与别名)
3. [模板元编程之一：成员函数指针萃取](#3-模板元编程之一成员函数指针萃取)
4. [模板元编程之二：SFINAE 与 enable_if](#4-模板元编程之二sfinae-与-enable_if)
5. [模板元编程之三：参数包与 index_sequence](#5-模板元编程之三参数包与-index_sequence)
6. [宏与模板的组合：自动生成事件指令分发代码](#6-宏与模板的组合自动生成事件指令分发代码)
7. [C++20 简写函数模板与 std::invoke](#7-c20-简写函数模板与-stdinvoke)
8. [智能指针与对象生命周期](#8-智能指针与对象生命周期)
9. [移动语义与特殊成员函数](#9-移动语义与特殊成员函数)
10. [Lambda、std::function 与回调](#10-lambdastdfunction-与回调)
11. [STL 与现代标准库用法](#11-stl-与现代标准库用法)
12. [面向对象与多态](#12-面向对象与多态)
13. [单例与常见设计模式](#13-单例与常见设计模式)
14. [预处理宏与条件编译](#14-预处理宏与条件编译)
15. [底层技巧：二进制布局、类型双关与手动内存](#15-底层技巧二进制布局类型双关与手动内存)
16. [工程中未使用的现代特性](#16-工程中未使用的现代特性)
17. [代码中的潜在坑与改进建议](#17-代码中的潜在坑与改进建议)
18. [速查表](#18-速查表)

---

## 1. 工程中的语法分布总览

先给出一张“语法 → 位置 → 用途”的速查表，后文逐项展开。

| 语法/特性 | 主要位置 | 用途 |
|---|---|---|
| 类模板、别名模板 | `src/Point.h`、`src/Types.h` | 二维/三维坐标、方形地图容器 |
| 可变参数模板 | `src/FunctionTrait.h`、`src/GameUtil.h` | 统计成员函数参数个数、日志转发 |
| 成员函数指针偏特化 | `src/FunctionTrait.h` | 编译期萃取函数返回值和参数个数 |
| `std::enable_if` SFINAE | `src/Event.h`、`src/Script.h` | 根据返回类型选择重载 |
| `std::index_sequence` | `src/Event.h`、`src/Script.h` | 把运行时数组展开成函数实参 |
| `decltype` + `constexpr` | `src/Script.cpp` | 编译期得到指令参数个数 |
| 宏 + 模板 + Lambda | `src/Script.cpp`、`src/Event.cpp` | 批量注册 Lua 函数、生成 switch 分支 |
| C++20 `auto` 参数 | `src/Script.cpp` | 简写函数模板，接收任意可调用对象 |
| `std::invoke` | `src/Script.cpp`、`src/KYS2Script.cpp` | 统一调用成员函数指针 |
| `shared_ptr` / `enable_shared_from_this` | `src/RunNode.h`、`src/RunNode.cpp` | UI/场景树的所有权管理 |
| `unique_ptr` + 纯虚接口 | `src/BattleNetwork.h/.cpp` | 联机对象工厂、多态销毁 |
| 移动构造 / `= delete` / `noexcept` | `mod/BattleConfig.h/.cpp` | 只可移动的战斗特效对象树 |
| `std::function` | `src/DrawableOnCall.*`、`mod/BattleConfig.h` | 回调注入、类型擦除的策略 |
| Lambda 捕获 `this` / `[&]` | `src/BattleNetwork.cpp`、`src/SuperMenuText.cpp` | 异步回调、搜索匹配 |
| `std::tuple` 字典序比较 | `src/BattleScene.cpp` | 多关键字排序 |
| `std::reference_wrapper` | `mod/BattleMod.cpp` | 可重新绑定的引用、避免字符串拷贝 |
| `std::pair<int&, int>` | `src/BattleScene.cpp` | 把动画绑定到真实成员变量 |
| `std::priority_queue` + 函数对象 | `src/Scene.cpp` | A* 寻路的最小堆 |
| `union` 类型双关 | `src/ParticleSystem.cpp` | 整数位模式转 float 的快速随机数 |
| `reinterpret_cast` | `src/Application.cpp` | 把 POD 数组按字节写入文件 |
| `static_assert` | `src/BattleNetwork.h/.cpp` | 校验结构体大小、哈希长度 |
| `enum class` | `src/Types.h`、`src/Object.h`、`mod/BattleConfig.h` | 强类型枚举 |
| 条件编译替代实现 | `src/BattleNetwork.h` | 无网络库时提供同签名空实现 |

工程中最“硬核”的部分集中在三条线上：

1. **事件脚本解释器**：`FunctionTrait.h` → `Event.h` → `Event.cpp` / `Script.cpp`，用模板元编程把“指令 opcode + 参数数组”自动映射到 C++ 成员函数。
2. **战斗特效配置系统**：`mod/BattleConfig.h` + `mod/BattleMod.cpp`，用多态、`unique_ptr`、移动语义和 `std::function` 搭出一棵可配置的效果树。
3. **场景/UI 树**：`RunNode` 及其大量子类，用 `shared_ptr` + `enable_shared_from_this` + 虚函数钩子实现类似游戏引擎的节点系统。

---

## 2. 类模板、函数模板与别名

### 2.1 类模板 `Point_<T>`：同一份代码支持 int 和 double

`src/Point.h:13-72` 定义了一个三维坐标模板：

```cpp
template <typename T>
struct Point_
{
public:
    Point_() {}
    Point_(T x1, T y1, T z1 = 0) : x(x1), y(y1), z(z1) {}
    T x{ 0 }, y{ 0 }, z{ 0 };

    T norm()
    {
        return sqrt(x * x + y * y + z * z);
    }

    Point_<T>& normTo(T n)
    {
        T n1 = sqrt(x * x + y * y + z * z);
        if (n1 != 0)
        {
            x *= n / n1;
            y *= n / n1;
            z *= n / n1;
        }
        return *this;
    }

    Point_<T>& operator*=(double f)
    {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }

    Point_<T>& operator+=(const Point_<T>& p)
    {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }

    Point_<T>& rotate(double angle)
    {
        double angle0 = getAngle();
        angle = angle0 + angle;
        auto n = sqrt(x * x + y * y);
        x = n * cos(angle);
        y = n * sin(angle);
        return *this;
    }

    double getAngle()
    {
        return atan2f(y, x);
    }
};
```

要点：

- `T x{ 0 }, y{ 0 }, z{ 0 };` 是 **C++11 默认成员初始化器**（default member initializer），即使使用默认构造函数，成员也会被零初始化。
- 成员函数返回 `Point_<T>&`，支持链式调用：`p.normTo(1).rotate(0.5);`。
- 模板参数 `T` 同时决定存储类型和 `norm()` 的返回类型。`Point_<int>::norm()` 会把 `sqrt` 的结果截断成 `int`，这是一个隐含的精度陷阱。
- `rotate` 中使用 `auto n = sqrt(...)`，`sqrt` 返回 `double`，所以 `n` 是 `double`，与 `T` 无关。

### 2.2 非成员运算符模板：支持 `2 * p` 与 `p * 2`

`src/Point.h:74-102` 把运算符定义成 **自由函数模板**，而不是成员函数：

```cpp
template <typename T>
inline Point_<T> operator+(const Point_<T> l, const Point_<T> r)
{
    return Point_<T>(l.x + r.x, l.y + r.y, l.z + r.z);
}

template <typename T>
inline Point_<T> operator-(const Point_<T> l, const Point_<T> r)
{
    return Point_<T>(l.x - r.x, l.y - r.y, l.z - r.z);
}

template <typename T>
inline Point_<T> operator-(const Point_<T> l)
{
    return Point_<T>(-l.x, -l.y, -l.z);
}

template <typename T>
inline Point_<T> operator*(double f, const Point_<T> p)
{
    return Point_<T>(p.x * f, p.y * f, p.z * f);
}

template <typename T>
inline Point_<T> operator*(const Point_<T> p, double f)
{
    return Point_<T>(p.x * f, p.y * f, p.z * f);
}
```

为什么用自由函数而不是成员函数？

- 成员运算符的左操作数必须是 `Point_<T>` 类型，无法写 `2 * p`。
- 自由函数版本可以同时提供 `operator*(double, Point)` 和 `operator*(Point, double)`，实现交换律。
- 参数按值传递（`const Point_<T> l`）在这里是合理的：对象只有 3 个 `T`，复制成本低，而且可以直接修改形参。

### 2.3 别名模板：`using Point = Point_<int>`

`src/Point.h:104-105`：

```cpp
using Point = Point_<int>;
using Pointf = Point_<double>;
```

`using` 别名是 C++11 的语法，比 `typedef` 更直观，而且可以带模板参数（别名模板）。这里把同一份模板实例化成“整数网格坐标”和“浮点亚像素坐标”两种类型：

- `Point` 用于地图格子坐标（`x/y` 是整数格）。
- `Pointf` 用于角色的亚像素位置、速度、加速度（`src/Types.h:295-299`）。

这种“一个模板 + 两个别名”的写法避免了写两套 `PointInt` / `PointDouble` 类。

### 2.4 类模板 `MapSquare<T>`：一个方形二维数组

`src/Types.h:9-63`：

```cpp
template <typename T>
struct MapSquare
{
    MapSquare() {}
    MapSquare(int size) : MapSquare() { resize(size); }

    ~MapSquare()
    {
        if (data_)
        {
            delete[] data_;
        }
    }

    // 不会保留原始数据
    void resize(int x)
    {
        if (data_)
        {
            delete[] data_;
        }
        data_ = new T[x * x];
        line_ = x;
    }

    T& data(int x, int y) { return data_[x + line_ * y]; }
    T& data(int x) { return data_[x]; }
    int size() { return line_; }
    int squareSize() { return line_ * line_; }

    void setAll(T v)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            data_[i] = v;
        }
    }

    void copyTo(MapSquare* ms)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            ms->data_[i] = data_[i];
        }
    }

    void copyFrom(MapSquare* ms)
    {
        for (int i = 0; i < squareSize(); i++)
        {
            data_[i] = ms->data_[i];
        }
    }

private:
    T* data_ = nullptr;
    int line_ = 0;
};
```

要点：

- 这是一个“模板化的 RAII 容器”：构造时 `data_ = nullptr`，`resize` 负责 `new[]`，析构函数负责 `delete[]`。
- `T& data(int x, int y)` 返回引用，调用方可以直接写 `map.data(x, y) = 5;`，避免 operator[] 的额外封装。
- 索引公式是行主序 `x + line_ * y`。
- **它没有定义拷贝构造和拷贝赋值**。如果按值复制 `MapSquare`，两个对象会指向同一块 `data_`，析构时 double free。工程里通过指针持有它来规避：
  ```cpp
  MapSquare<Role*>* position_layer_ = nullptr;   // src/Types.h:204
  ```
  这是典型的“Rule of Three 缺失”案例，后文第 17 节会展开。

`src/Types.h:63` 又用别名把它特化成整数地图：

```cpp
using MapSquareInt = MapSquare<MAP_INT>;   // MAP_INT = int16_t
```

### 2.5 函数模板：混合类型参数

`src/GameUtil.h:44-56`：

```cpp
// 返回限制值
template <typename T, typename T2>
static T limit(T current, T2 min_value, T2 max_value)
{
    if (current < min_value)
    {
        current = min_value;
    }
    if (current > max_value)
    {
        current = max_value;
    }
    return current;
}

// limit2 是直接修改引用值，有两个重载
static void limit2(int& current, int min_value, int max_value)
{
    current = limit(current, min_value, max_value);
}

static void limit2(int16_t& current, int min_value, int max_value)
{
    current = limit(current, min_value, max_value);
}

static void limit2(uint16_t& current, int min_value, int max_value)
{
    current = limit(current, min_value, max_value);
}
```

要点：

- `T` 和 `T2` 是两个独立的模板参数，允许 `limit(short_value, 0, 100)` 这类混合类型调用。
- 返回类型固定为 `T`，所以 `current` 的类型决定返回值类型。
- `limit2` 通过重载解决“引用不能绑定到临时量/类型不匹配”的问题：`int&`、`int16_t&`、`uint16_t&` 各一个版本。
- 这里没有用 C++17 的 `std::clamp`，而是手写 if，原因是历史代码和类型转换控制。

### 2.6 可变参数模板：`LOG(Args&&... args)`

`src/GameUtil.h:91-95`：

```cpp
template <typename... Args>
static void LOG(Args&&... args)
{
    fmt1::print(stdout, args...);
}
```

要点：

- `typename... Args` 是 **模板参数包**，`Args&&... args` 是 **函数参数包**。
- `Args&&` 是 **转发引用**（forwarding reference）：当实参是左值时 `Args` 推导为 `T&`，当实参是右值时推导为 `T`。
- 这里直接把 `args...` 展开传给 `fmt1::print`，没有用 `std::forward`，因为 `fmt1::print` 的形参本身是可变参数模板并按值/转发接收；严格来说若要保持值类别，应写 `std::forward<Args>(args)...`。
- 调用示例：`GameUtil::LOG("hp = {}, mp = {}\\n", hp, mp);`，参数个数和类型完全由调用点决定。

### 2.7 类内静态常量与类型别名

`src/BattleNetwork.h:26`：

```cpp
static const std::size_t VALSIZE = 32;
```

在类内用 `static const`（整型/枚举）初始化，可以作为数组大小和模板实参：

```cpp
std::array<unsigned char, VALSIZE> version = { 0 };
std::vector<std::array<unsigned char, VALSIZE>> validations_;
```

`src/Engine.h:33-43` 用了一组 `using` 把 SDL 类型“改名”：

```cpp
using AudioCallback = std::function<void(uint8_t*, int)>;
using BP_Renderer = SDL_Renderer;
using BP_Window = SDL_Window;
using BP_Texture = SDL_Texture;
using BP_Rect = SDL_Rect;
using BP_Color = SDL_Color;
using BP_Keycode = SDL_Keycode;
using BP_Surface = SDL_Surface;
using BP_GameController = SDL_GameController;
using BP_Haptic = SDL_Haptic;
```

这是 **门面/适配层** 手法：上层代码只认 `BP_*`，将来换底层（例如从 SDL2 换到别的渲染库）时只需要改这一处别名和封装函数。

---

## 3. 模板元编程之一：成员函数指针萃取

整个事件系统的“魔法”来自一个只有 25 行的头文件：`src/FunctionTrait.h`。

```cpp
#pragma once
#include <cstddef>
#include <type_traits>

template <typename F, typename C, typename... Args>
struct arg_counter
{
};

template <typename F, typename C, typename... Args>
struct arg_counter<F (C::*)(Args...), C>
{
    static constexpr std::size_t value = sizeof...(Args);
};

template <typename F, typename C, typename T, typename... Args>
struct check_return_type
{
};

template <typename F, typename C, typename T, typename... Args>
struct check_return_type<F (C::*)(Args...), C, T>
{
    static constexpr bool value = std::is_same<F, T>::value;
};
```

### 3.1 主模板 + 偏特化

`arg_counter` 的第一个模板参数不是一个普通类型，而是 **成员函数指针类型**。偏特化写的是：

```cpp
arg_counter<F (C::*)(Args...), C>
```

- `F`：成员函数的返回类型。
- `C`：成员函数所属的类。
- `Args...`：参数类型包。
- `C::*` 是“指向类 `C` 成员的指针”语法；`F (C::*)(Args...)` 就是“指向 `C` 的、返回 `F`、参数为 `Args...` 的成员函数”的类型。

因此，当写下：

```cpp
arg_counter<decltype(&Event::oldTalk), Event>
```

编译器会匹配偏特化，得到 `value = sizeof...(Args)`，也就是 `oldTalk` 的参数个数。

### 3.2 `sizeof...` 与 `static constexpr`

`sizeof...(Args)` 是 **参数包大小运算符**，在编译期求值。它和 `sizeof(Args)` 不同：前者返回包中元素个数，后者对每个元素做 `sizeof`（通常不是想要的结果）。

`static constexpr std::size_t value = ...;` 把结果变成编译期常量，因此可以用于：

```cpp
std::array<int, arg_count> args;   // arg_count 必须是常量表达式
```

### 3.3 返回类型检查

`check_return_type` 的偏特化：

```cpp
struct check_return_type<F (C::*)(Args...), C, T>
{
    static constexpr bool value = std::is_same<F, T>::value;
};
```

它回答的问题是：“这个成员函数的返回类型是不是 `T`？”

- `check_return_type<decltype(&Event::oldTalk), Event, void>::value` → `true`
- `check_return_type<decltype(&Event::tryBattle), Event, bool>::value` → `true`

这两个 trait 的组合，使得后续代码可以 **在编译期知道每个事件指令函数的签名**，从而自动生成参数读取和返回值处理代码，而不必手写 60 多个 `case`。

### 3.4 这个 trait 的局限

- 只匹配 **非 const、非 noexcept、非可变参数 C 风格** 的普通成员函数指针。若函数是 `const` 成员，类型是 `F (C::*)(Args...) const`，当前偏特化匹配不上。
- 如果成员函数被重载，`&Event::foo` 会产生歧义，必须先 `static_cast` 到具体签名。
- 主模板没有定义 `value`，匹配失败时会在使用 `::value` 的地方报“没有成员 value”，错误信息不如 `static_assert` 友好。

---

## 4. 模板元编程之二：SFINAE 与 enable_if

### 4.1 问题：同名函数，只差返回类型

`Event` 里的事件函数有两类：

- 返回 `void` 的普通指令（例如 `oldTalk`、`addItem`）；
- 返回 `bool` 的条件指令（例如 `tryBattle`、`askJoin`），根据返回值决定跳转偏移。

`Event` 需要两个 `runner_impl` 重载，但 C++ **不能仅靠返回类型重载函数**。工程用 `std::enable_if` 把返回类型变成 SFINAE 条件。

### 4.2 `Event.h` 中的实现

`src/Event.h:182-214`：

```cpp
template <typename F, typename C, std::size_t... I>
typename std::enable_if<check_return_type<F, C, void>::value, void>::type
runner_impl(F f, C* c, const std::vector<int>& e, int& i, std::index_sequence<I...>)
{
    auto cur_i = i;
    i += sizeof...(I) + 1;
    print_e(e, cur_i + 1, sizeof...(I));
    (c->*f)(e[I + cur_i + 1]...);
}

template <typename F, typename C, std::size_t... I>
typename std::enable_if<check_return_type<F, C, bool>::value, void>::type
runner_impl(F f, C* c, const std::vector<int>& e, int& i, std::index_sequence<I...>)
{
    auto cur_i = i;
    i += sizeof...(I) + 1;
    print_e(e, cur_i + 1, sizeof...(I) + 2);
    if ((c->*f)(e[I + cur_i + 1]...))
    {
        i += e[i];
    }
    else
    {
        i += e[i + 1];
    }
    i += 2;
}

template <typename F, typename C>
void runner(F f, C* c, const std::vector<int>& e, int& i)
{
    runner_impl(f, c, e, i, std::make_index_sequence<arg_counter<F, C>::value>{});
}
```

### 4.3 `std::enable_if` 的原理

```cpp
typename std::enable_if<条件, 返回类型>::type
```

- 条件为 `true` 时，`enable_if<true, T>` 内部有 `using type = T;`，整个表达式就是 `T`。
- 条件为 `false` 时，`enable_if<false, T>` 内部 **没有** `type` 成员，发生 **替换失败**。
- 在函数模板的重载决议中，替换失败不是编译错误，而是把这个候选从重载集合中移除，这就是 **SFINAE**（Substitution Failure Is Not An Error）。

因此：

- 当 `F` 是返回 `void` 的成员函数指针时，第一个 `runner_impl` 的返回类型是 `void`，第二个的返回类型替换失败 → 只剩第一个。
- 当 `F` 返回 `bool` 时，反过来。

### 4.4 `(c->*f)(...)`：通过成员函数指针调用

```cpp
(c->*f)(e[I + cur_i + 1]...);
```

- `c` 是对象指针，`f` 是成员函数指针。
- `c->*f` 是“通过对象指针调用成员函数指针”的运算符；等价的显式写法是 `(c->*f)(...)` 或 `((*c).*f)(...)`。
- 后面紧跟 `(...)` 完成调用。
- 参数是 `e[I + cur_i + 1]...`：利用 `I...` 这个索引包，把数组元素按下标展开成多个实参。

假设 `oldTalk(int talk_id, int head_id, int style)`，`arg_count = 3`，`make_index_sequence<3>` 产生 `index_sequence<0,1,2>`，展开后就是：

```cpp
(c->*f)(e[0 + cur_i + 1], e[1 + cur_i + 1], e[2 + cur_i + 1]);
```

即 `e[cur_i+1]`、`e[cur_i+2]`、`e[cur_i+3]`。

### 4.5 指令指针的推进

`void` 版本：

```cpp
auto cur_i = i;
i += sizeof...(I) + 1;      // 1 个 opcode + N 个参数
```

`bool` 版本：

```cpp
i += sizeof...(I) + 1;      // 先跳过 opcode 和参数
if ((c->*f)(...))
{
    i += e[i];              // 条件为真：加上“真跳转偏移”
}
else
{
    i += e[i + 1];          // 条件为假：加上“假跳转偏移”
}
i += 2;                     // 再跳过两个偏移量本身
```

这与 `src/Event.cpp` 中 `REGISTER_INSTRUCT` 生成的 `case` 配合使用：

```cpp
#define REGISTER_INSTRUCT(code, function) \
    { \
    case (code): \
        fmt1::print("{} ", #function); \
        runner(&Event::function, this, e, i); \
        break; \
    }
```

`REGISTER_INSTRUCT(6, tryBattle)` 会生成 `case 6: ... runner(&Event::tryBattle, this, e, i);`。`runner` 根据 `&Event::tryBattle` 的类型自动选择 `bool` 版本，并自动读取两个参数、处理跳转。

### 4.6 `Script.h` 中的另一个版本

`src/Script.h:30-50` 用同样的技巧处理 Lua 调用：

```cpp
template <typename F, typename C, std::size_t... I, std::size_t N>
static auto runner_impl(F f, C* c, const std::array<int, N>& e, std::index_sequence<I...>)
{
    return (c->*f)(e[I]...);
}

template <typename F, typename C, std::size_t N>
static typename std::enable_if<check_return_type<F, C, void>::value, int>::type
runner(F f, C* c, const std::array<int, N>& e, lua_State* L)
{
    runner_impl(f, c, e, std::make_index_sequence<arg_counter<F, C>::value> {});
    return 0;
}

template <typename F, typename C, std::size_t N>
static typename std::enable_if<check_return_type<F, C, bool>::value, int>::type
runner(F f, C* c, const std::array<int, N>& e, lua_State* L)
{
    lua_pushboolean(L, runner_impl(f, c, e, std::make_index_sequence<arg_counter<F, C>::value> {}));
    return 1;
}
```

区别：

- 这里用 `std::array<int, N>` 而不是 `std::vector<int>`，因为 Lua 注册函数时参数个数在编译期已知，数组大小也编译期确定。
- `runner_impl` 的返回类型写成 `auto`，由成员函数的真实返回类型推导：`void` 或 `bool`。
- `runner` 的返回类型是 `int`，因为 Lua C 函数约定返回“压栈的结果个数”：`void` 返回 0，`bool` 返回 1（通过 `lua_pushboolean` 压入一个布尔值）。

---

## 5. 模板元编程之三：参数包与 index_sequence

### 5.1 参数包展开的三种场景

`std::index_sequence<I...>` 是一个空类模板，只携带 `0, 1, ..., N-1` 这组下标。常见用法：

```cpp
template <typename F, typename C, std::size_t... I>
void call(F f, C* c, const std::vector<int>& e, std::index_sequence<I...>)
{
    (c->*f)(e[I]...);
}

// 调用：
call(&Event::oldTalk, this, e, std::make_index_sequence<3>{});
```

`std::make_index_sequence<3>` 是 `std::index_sequence<0, 1, 2>` 的别名。展开后：

```cpp
(c->*f)(e[0], e[1], e[2]);
```

### 5.2 为什么需要“tag 参数”

`runner_impl` 的最后一个参数 `std::index_sequence<I...>` 没有名字，也不参与实际逻辑，只用于让编译器推导出 `I...`。这是模板元编程中的 **tag dispatch** 技巧：

- 调用方不需要手写 `0,1,2,...`；
- 被调用方通过模板参数包拿到下标；
- 下标在编译期确定，生成的代码没有循环开销。

### 5.3 `sizeof...(I)` 与 `sizeof...(Args)`

两者都是“包大小”：

- `sizeof...(I)` 是索引个数，等于函数参数个数；
- `sizeof...(Args)` 是函数参数类型个数。

在 `Event::runner_impl` 里，`sizeof...(I)` 用来计算指令长度：

```cpp
i += sizeof...(I) + 1;
```

### 5.4 编译期与运行期的分界

`arg_count`、`index_sequence`、`enable_if` 都在编译期完成；运行时只剩下：

- 从 `e` 数组读取整数；
- 通过函数指针调用；
- 修改 `i`。

因此事件解释器的热路径非常轻量，没有反射、没有字符串查表、没有虚函数。

---

## 6. 宏与模板的组合：自动生成事件指令分发代码

### 6.1 事件解释器的工作方式

游戏事件是 `kdef` 文件中的一串 `int16_t`。每个事件由若干条指令组成，指令格式通常是：

```text
[opcode] [参数1] [参数2] ... [参数N]
```

`Event::callEvent` 从 `i = 0` 开始，读取 `e[i]` 作为 opcode，然后 `switch` 到对应函数，执行完由 `runner` 负责把 `i` 推进到下一条指令。

### 6.2 `Event.cpp` 中的 switch 生成宏

`src/Event.cpp:147-160`：

```cpp
// 这些宏仅为了在事件程序中简化代码，不要用在其他地方
#define REGISTER_INSTRUCT(code, function) \
    { \
    case (code): \
        fmt1::print("{} ", #function); \
        runner(&Event::function, this, e, i); \
        break; \
    }

    // ...
    switch (e[i])
    {
        REGISTER_INSTRUCT(-1, forceExit);
        REGISTER_INSTRUCT(1, oldTalk);
        REGISTER_INSTRUCT(2, addItem);
        REGISTER_INSTRUCT(3, modifyEvent);
        REGISTER_INSTRUCT(4, isUsingItem);
        REGISTER_INSTRUCT(5, askBattle);
        // ...
    }
```

宏展开后就是普通的 `case` 标签：

```cpp
case 1:
    fmt1::print("{} ", "oldTalk");
    runner(&Event::oldTalk, this, e, i);
    break;
```

两个预处理技巧：

1. **字符串化 `#function`**：把宏参数 `oldTalk` 变成字符串 `"oldTalk"`，用于日志。
2. **`&Event::function`**：宏参数直接拼接成成员函数指针，传给模板 `runner`。

因为 `function` 同时出现在 `#function` 和 `&Event::function` 中，宏只需要写一次名字，既打印日志又取函数地址。

### 6.3 为什么不用手写参数读取

没有模板时，每条指令都要写：

```cpp
case 1:
    oldTalk(e[i + 1], e[i + 2], e[i + 3]);
    i += 4;
    break;
```

60 多条指令意味着 60 多处容易写错的下标和长度。模板 trait 把“参数个数”从函数签名里自动算出来，`runner` 统一负责读取参数和推进 `i`，新增指令只需加一行 `REGISTER_INSTRUCT(code, func)`。

### 6.4 `Script.cpp` 中的 Lua 注册宏

`src/Script.cpp:110-127`：

```cpp
#define REGISTER_INSTRUCT_ALIAS(name, function) \
    { \
        auto function = [](lua_State* L) -> int \
        { \
            if (Event::getInstance()->isExiting()) { return 0; } \
            constexpr std::size_t arg_count = arg_counter<decltype(&Event::function), Event>::value; \
            std::array<int, arg_count> args; \
            for (int i = 0; i < arg_count; i++) \
            { \
                args[i] = lua_tonumber1(L, i + 1); \
            } \
            return runner(&Event::function, Event::getInstance(), args, L); \
        }; \
        std::string name_str = name; \
        std::transform(name_str.begin(), name_str.end(), name_str.begin(), ::tolower); \
        lua_register(lua_state_, name_str.c_str(), function); \
    }

#define REGISTER_INSTRUCT(function) REGISTER_INSTRUCT_ALIAS(#function, function)
```

这段宏同时用到了：

- **宏参数替换**：`REGISTER_INSTRUCT(oldTalk)` → `REGISTER_INSTRUCT_ALIAS("oldTalk", oldTalk)`。
- **字符串化**：`#function` → `"oldTalk"`。
- **局部 Lambda**：`auto oldTalk = [](lua_State* L) -> int { ... };`。无捕获 lambda 可以隐式转换为函数指针 `int (*)(lua_State*)`，正好满足 `lua_register` 的参数类型 `lua_CFunction`。
- **`decltype` + `constexpr`**：`decltype(&Event::oldTalk)` 得到成员函数指针类型，`arg_counter<...>::value` 是编译期常量。
- **`std::array<int, arg_count>`**：数组大小必须是常量表达式，正好由 trait 提供。
- **`runner` 的 SFINAE 分派**：返回 `void` 的指令返回 0 个 Lua 结果，返回 `bool` 的指令压入一个布尔值并返回 1。

### 6.5 `decltype` 在这里的作用

```cpp
constexpr std::size_t arg_count =
    arg_counter<decltype(&Event::function), Event>::value;
```

- `&Event::oldTalk` 的类型是 `void (Event::*)(int, int, int)`。
- `decltype(&Event::oldTalk)` 就是这个类型本身。
- 把它作为 `arg_counter` 的第一个模板实参，匹配偏特化，得到 `sizeof...(Args) == 3`。

注意：`decltype` 对“带括号的表达式”和“不带括号的成员访问”规则不同：

- `decltype(&Event::oldTalk)` → 成员函数指针类型。
- `decltype((&Event::oldTalk))` → 左值引用类型，不能匹配 trait。

这是 `decltype` 的一个经典细节。

### 6.6 宏的代价

这种写法很紧凑，但可读性和调试体验较差：

- 宏里的 `function` 既是变量名又是成员名，展开后靠作用域区分；
- 编译错误会指向宏展开后的代码，堆栈不直观；
- 宏没有类型检查，写错函数名会在 `&Event::xxx` 处报错。

工程中的做法是“用宏消除重复，但把真正的逻辑放进模板函数”，这是宏与模板配合的典型平衡。

---

## 7. C++20 简写函数模板与 std::invoke

### 7.1 `auto` 参数：省略 `template` 关键字

`src/Script.cpp:11`：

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
            char* p = (char*)(std::invoke(getDataFromIndex, Save::getInstance(), index)) + info.offset;
            if (info.type == 0)
            {
                if (n == 2)
                {
                    lua_pushnumber(L, *(int*)p);
                }
                else
                {
                    *(int*)p = lua_tonumber(L, 3);
                }
            }
            else
            {
                if (n == 2)
                {
                    lua_pushstring(L, p);
                }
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
    if (n == 2)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
```

`auto data_name, auto getDataFromIndex` 是 **C++20 的简写函数模板**（abbreviated function template），等价于：

```cpp
template <typename T1, typename T2>
int rModifier(T1 data_name, T2 getDataFromIndex, lua_State* L);
```

每个 `auto` 参数都引入一个独立的模板参数。调用点：

```cpp
return rModifier("Role", &Save::getRole, L);       // src/Script.cpp:336
return rModifier("Item", &Save::getItem, L);       // src/Script.cpp:343
return rModifier("Magic", &Save::getMagic, L);     // src/Script.cpp:350
return rModifier("SubMapInfo", &Save::getSubMapInfo, L);
return rModifier("Shop", &Save::getShop, L);
```

第一次调用实例化 `T1 = const char*`（数组实参按值传递时退化为指针）、`T2 = Role* (Save::*)(int)`；第二次是另一个实例。`data_name` 被传给 `getFieldInfo(const std::string&)`，`const char*` 会隐式构造 `std::string`。

### 7.2 `std::invoke`：统一调用“可调用物”

```cpp
char* p = (char*)(std::invoke(getDataFromIndex, Save::getInstance(), index)) + info.offset;
```

`getDataFromIndex` 可能是：

- 成员函数指针 `&Save::getRole`；
- 普通函数指针；
- 函数对象；
- lambda。

`std::invoke(f, obj, args...)` 会自动处理：

- 成员函数指针：`(obj->*f)(args...)`；
- 成员数据指针：`obj->*f`；
- 普通可调用对象：`f(args...)`。

因此 `rModifier` 不需要为每种 `getXxx` 写不同的调用语法。这是 C++17 的 `<functional>` 工具。

### 7.3 手写反射：字段偏移表

`NewSave` 用一张表描述每个结构体的字段：

```cpp
// src/NewSave.h:11-20
struct FieldInfo
{
    std::string name;
    int type;       // 0-int, 1-char
    int offset;
    size_t length;
    int col = -1;
    FieldInfo() {}
    FieldInfo(const std::string& n, int t, int o, size_t l, int c = -1)
        : name(n), type(t), offset(o), length(l), col(c) {}
};
```

`src/NewSave.cpp:8-10` 用宏生成 `FieldInfo`：

```cpp
#define GET_OFFSET(field) (int((char*)(&(a.field)) - (char*)(&a)))
#define BIND_FIELD_INT(key, field) \
    FieldInfo(key, 0, GET_OFFSET(field), sizeof(a.field))
#define BIND_FIELD_TEXT(key, field) \
    FieldInfo(key, 1, GET_OFFSET(field), sizeof(a.field))
```

使用处：

```cpp
void NewSave::initDBFieldInfo()
{
    if (base_.size() == 0)
    {
        Save::BaseInfo a;
        base_ =
        {
            BIND_FIELD_INT("衡山1", hengshan1),
            BIND_FIELD_INT("爱衡山1", love_hengshan1),
            // ...
        };
    }
}
```

要点：

- `GET_OFFSET` 用“成员地址减去对象地址”计算字段偏移，本质上是手写 `offsetof`。
- 宏体里隐含了局部变量名 `a`，所以宏只能在定义了 `a` 的作用域使用。这是宏的“隐式依赖”，很容易踩坑。
- 标准库有 `offsetof`，但要求类型是 standard-layout；这里的存档结构基本满足，用 `offsetof(Save::BaseInfo, hengshan1)` 更规范。
- 得到偏移后，`rModifier` 通过 `(char*)对象 + offset` 直接读写字段，实现“按字段名访问”的简易反射。这依赖对象布局、对齐和字节序，属于不可移植的底层技巧。

### 7.4 这段代码的风险

- 通过 `(int*)p` 写入 `int` 字段，若 `p` 未按 `int` 对齐，是未定义行为；这里偏移来自真实成员，通常对齐正确。
- `memcpy(p, str.c_str(), str.size())` 前只 `memset(p, 0, info.length)`，若 `str.size() > info.length` 会越界。代码没有截断检查。
- 字段表与结构体定义必须手工保持一致，结构体改字段顺序时表不会自动更新。

---

## 8. 智能指针与对象生命周期

### 8.1 `enable_shared_from_this`：从 `this` 得到 `shared_ptr`

`src/RunNode.h:12`：

```cpp
class RunNode : public std::enable_shared_from_this<RunNode>
```

`src/RunNode.cpp:481-518` 中：

```cpp
int RunNode::run(bool in_root /*= true*/)
{
    exit_ = false;
    visible_ = true;
    if (in_root)
    {
        addIntoDrawTop(shared_from_this());
    }
    // ...
    while (true)
    {
        if (root_.empty()) { break; }
        if (exit_) { break; }
        dealEventSelfChilds(true);
        if (exit_) { break; }
        drawAll();
        checkFrame();
        present();
    }
    running_ = false;
    onExit();
    if (in_root)
    {
        removeFromDraw(shared_from_this());
    }
    return result_;
}
```

为什么要 `shared_from_this()` 而不是 `std::shared_ptr<RunNode>(this)`？

- `std::shared_ptr<RunNode>(this)` 会创建一个 **新的控制块**，与原 `shared_ptr` 互不知情，最终导致 double delete。
- `enable_shared_from_this` 让对象内部保存一个 `weak_ptr`，`shared_from_this()` 返回与原所有者共享控制块的 `shared_ptr`。
- 前提：对象必须已经由 `shared_ptr` 管理（例如 `std::make_shared<T>()`）。如果对象是栈对象，调用 `shared_from_this()` 会抛 `std::bad_weak_ptr`。

工程中的节点几乎都通过 `std::make_shared` 创建：

```cpp
// src/Application.cpp:100
auto s = std::make_shared<KYS2TittleScene>();
```

因此可以安全使用 `shared_from_this()`。

### 8.2 静态根列表：场景/UI 树的复合结构

`src/RunNode.h:16`：

```cpp
static std::vector<std::shared_ptr<RunNode>> root_;   // 所有需要绘制的内容
```

`src/RunNode.h:60-78`：

```cpp
static void addIntoDrawTop(std::shared_ptr<RunNode> element) { root_.push_back(element); }
static std::shared_ptr<RunNode> removeFromDraw(std::shared_ptr<RunNode> element);

void addChild(std::shared_ptr<RunNode> element);
void addChild(std::shared_ptr<RunNode> element, int x, int y);

template <typename T>
std::shared_ptr<T> addChild()
{
    auto p = std::make_shared<T>();
    addChild(p);
    return p;
}

template <typename T>
std::shared_ptr<T> addChild(int x, int y)
{
    auto p = std::make_shared<T>();
    addChild(p, x, y);
    return p;
}
```

要点：

- `root_` 持有强引用，保证正在显示的节点不会被销毁。
- 每个节点有 `childs_`（`std::vector<std::shared_ptr<RunNode>>`），形成一棵树。
- `addChild<T>()` 是 **成员函数模板**，把“创建对象 + 加入子节点 + 返回具体类型指针”三步合成一句：
  ```cpp
  auto button = addChild<Button>();
  ```
  返回 `std::shared_ptr<Button>`，比返回 `shared_ptr<RunNode>` 更好用，不需要再向下转型。
- `addChild` 按值接收 `shared_ptr`，会复制一次引用计数；这是有意为之，调用方和树共享所有权。

### 8.3 `dynamic_pointer_cast`：安全向下转型

`src/RunNode.h:215-224`：

```cpp
template <class T>
static std::shared_ptr<T> getPointerFromRoot()
{
    for (int i = root_.size() - 1; i >= 0; i--)
    {
        std::shared_ptr<T> ptr = std::dynamic_pointer_cast<T>(root_[i]);
        if (ptr) { return ptr; }
    }
    return nullptr;
}
```

`dynamic_pointer_cast<T>` 等价于“对裸指针做 `dynamic_cast`，成功则返回共享同一控制块的新 `shared_ptr`，失败返回空 `shared_ptr`”。

使用处（`src/KYS2SubScene.cpp:144`）：

```cpp
auto button = dynamic_pointer_cast<KYS2SSButton>(getChild(active_child_));
```

这比 `static_pointer_cast` 安全：类型不匹配时返回空指针，而不会产生未定义行为。

### 8.4 `unique_ptr` 工厂：多态对象的独占所有权

`src/BattleNetwork.h:137-146`：

```cpp
class BattleNetworkFactory
{
public:
    static std::unique_ptr<BattleNetwork> MakeHost(const std::string& id);
    static std::unique_ptr<BattleNetwork> MakeClient(const std::string& id);

private:
    static bool UI(BattleNetwork* net);
};
```

`src/BattleNetwork.cpp:276-300`：

```cpp
std::unique_ptr<BattleNetwork> BattleNetworkFactory::MakeHost(const std::string& id)
{
    auto host = std::make_unique<BattleHost>(id, "31111");
    host->asyncRun();
    if (!UI(host.get()))
    {
        return nullptr;
    }
    return std::move(host);
}

std::unique_ptr<BattleNetwork> BattleNetworkFactory::MakeClient(const std::string& id)
{
    auto client = std::make_unique<BattleClient>(id, "31112");
    client->asyncRun();
    if (!UI(client.get()))
    {
        return nullptr;
    }
    return std::move(client);
}
```

要点：

- `std::make_unique<BattleHost>(...)` 返回 `unique_ptr<BattleHost>`，隐式转换为 `unique_ptr<BattleNetwork>`（派生类到基类的移动）。
- 返回类型是基类 `unique_ptr`，调用方不需要知道具体是 Host 还是 Client。
- 多态销毁依赖基类的虚析构函数：
  ```cpp
  virtual ~BattleNetwork()
  {
      io_context_.stop();
      if (worker_.joinable())
      {
          worker_.join();
      }
  }
  ```
  如果没有虚析构，`delete` 基类指针不会调用派生类析构，是未定义行为。
- `UI(host.get())` 传入裸指针，表示 **非拥有观察者**：`UI` 只使用对象，不负责释放。
- `return std::move(host);` 是多余的：返回局部变量时编译器会自动把它当作右值（隐式移动），显式 `std::move` 反而可能阻止 NRVO。写成 `return host;` 更规范。

### 8.5 裸指针作为非拥有引用

工程中大量使用裸指针表示“不拥有”的关系：

```cpp
// src/Types.h
MapSquare<Role*>* position_layer_ = nullptr;
Magic* AI_Magic = nullptr;
Item* AI_Item = nullptr;

// src/BattleScene.h
std::vector<Role*> battle_roles_;
```

这些指针指向 `Save` 单例中 `std::vector<Role>`、`std::vector<Item>` 等容器里的元素。容器的生命周期由 `Save` 管理，战斗场景只借用。

使用裸指针的原因是：

- 避免 `shared_ptr` 的引用计数开销；
- 容器元素地址稳定（`std::vector` 在 `reserve`/不扩容时稳定；`std::map` 节点天然稳定）；
- 对象关系是“聚合/观察”，不是“拥有”。

风险是生命周期需要人工保证：`Save` 重新加载或 `vector` 扩容后，旧指针可能悬空。

### 8.6 `weak_ptr` 的缺席

工程没有使用 `weak_ptr`。`RunNode` 树只有父→子强引用，没有子→父引用，因此不会形成循环引用。如果将来给节点增加 `parent_` 强指针，就需要改成 `weak_ptr`，否则父子互相持有，永远无法释放。

---

## 9. 移动语义与特殊成员函数

`mod/BattleConfig.h` 是工程中移动语义最集中的地方。它实现了一套“战斗特效配置”的对象树：

- `SpecialEffect`：特效定义（id、描述）；
- `EffectIntsPair`：一次具体的效果参数；
- `Variable` / `Adder`：可配置的数值计算；
- `ProccableEffect` 及其子类：触发方式（单次、加权随机、优先级、计数器）。

### 9.1 右值引用参数：只接受临时对象

```cpp
// mod/BattleConfig.h:104, 115
RandomAdder(std::vector<int>&& items);
LinearAdder(double k, Variable&& v);
```

`std::vector<int>&&` 和 `Variable&&` 是 **右值引用**，只能绑定临时对象或被 `std::move` 的对象：

```cpp
// mod/BattleMod.cpp:388
adder = std::make_unique<RandomAdder>(std::move(range));

// mod/BattleMod.cpp:393
adder = std::make_unique<LinearAdder>(linearNode[u8"系数"].as<double>(), readVariable(linearNode));
```

`readVariable` 按值返回 `Variable`，是纯右值，可以直接绑定到 `Variable&&`。

构造函数内部再 `std::move` 到成员：

```cpp
// mod/BattleConfig.cpp:92
RandomAdder::RandomAdder(std::vector<int>&& items) : items_(std::move(items))
{
}

// mod/BattleConfig.cpp:106
LinearAdder::LinearAdder(double k, Variable&& v) : k_(k), v_(std::move(v))
{
}
```

注意：**具名的右值引用参数是左值**。`items` 的类型是 `std::vector<int>&&`，但表达式 `items` 本身是左值，所以必须再 `std::move(items)` 才能触发移动构造；直接写 `items_(items)` 会调用拷贝构造。

### 9.2 只可移动类型：`= delete` 拷贝

`mod/BattleConfig.h:123-133`：

```cpp
class VariableParam {
public:
    VariableParam(int base);
    int getVal(const Role* attacker, const Role* defender, const Magic* wg) const;
    void addAdder(std::unique_ptr<Adder> adder);

    VariableParam(const VariableParam&) = delete;
    VariableParam(VariableParam&& o) noexcept
        : base_(o.base_), adders_(std::move(o.adders_)) { }

private:
    int base_;
    std::vector<std::unique_ptr<Adder>> adders_;
};
```

要点：

- `std::vector<std::unique_ptr<Adder>>` 本身就让 `VariableParam` 的拷贝构造被隐式删除（`unique_ptr` 不可拷贝）。
- 显式写 `VariableParam(const VariableParam&) = delete;` 是为了让错误信息更清楚，也防止未来有人把 `unique_ptr` 换成可拷贝类型后意外恢复拷贝。
- 移动构造函数手动移动 `base_` 和 `adders_`。`base_` 是 `int`，拷贝即可；`adders_` 必须 `std::move`。
- 声明了移动构造函数后，编译器不会隐式生成拷贝构造函数和拷贝赋值运算符；拷贝赋值被定义为删除。因此这个类型 **只能移动构造，不能拷贝，也不能赋值**。
- 没有声明移动赋值运算符，所以 `VariableParam` 不支持 `a = std::move(b)`。如果需要，应补上：
  ```cpp
  VariableParam& operator=(VariableParam&&) noexcept = default;
  ```

`EffectParamPair`、`ProccableEffect`、`EffectSingle` 等也采用同样模式：

```cpp
// mod/BattleConfig.h:152-162
class EffectParamPair {
public:
    EffectParamPair(const SpecialEffect& effect, const std::string& desc);
    EffectIntsPair materialize(const Role* attacker, const Role* defender, const Magic* wg) const;
    void addParam(VariableParam&& vp);

    EffectParamPair(EffectParamPair&& o) noexcept
        : params_(std::move(o.params_)), eip_(o.eip_) { }
    EffectParamPair(const EffectParamPair&) = delete;

private:
    std::vector<VariableParam> params_;
    EffectIntsPair eip_;
};
```

- `params_` 是 `vector<VariableParam>`，元素只可移动，所以整个 vector 只能移动。
- `eip_` 是 `EffectIntsPair`，可拷贝，所以直接 `eip_(o.eip_)` 拷贝。
- 这个类被放在 `std::vector<EffectParamPair>` 中，vector 扩容时需要移动构造；`noexcept` 保证扩容时优先使用移动。

### 9.3 `noexcept` 为什么重要

`std::vector` 扩容时使用 `std::move_if_noexcept`：

- 如果元素的移动构造函数是 `noexcept`，或者元素不可拷贝，vector 使用移动；
- 否则，为了 **强异常安全保证**，vector 会使用拷贝构造（如果可拷贝），因为移动过程中抛异常可能导致原元素处于“已移走”的状态，无法回滚。

这里的类型大多不可拷贝，所以即使不写 `noexcept` 也只能移动；但写上 `noexcept` 是正确做法，能让标准库明确选择移动，并允许更多优化。

### 9.4 派生类的移动构造：先移动基类

`mod/BattleConfig.h:194-203`：

```cpp
class EffectSingle : public ProccableEffect {
public:
    EffectSingle(VariableParam&& p, std::vector<EffectParamPair>&& epps);
    std::vector<EffectIntsPair> proc(const Role* attacker, const Role* defender, const Magic* wg) override;

    EffectSingle(EffectSingle&& o) noexcept
        : ProccableEffect(std::move(o)),
          percentProb_(std::move(o.percentProb_)),
          effectPairs_(std::move(o.effectPairs_)) { }

    EffectSingle(const EffectSingle&) = delete;

private:
    VariableParam percentProb_;
    std::vector<EffectParamPair> effectPairs_;
};
```

- `ProccableEffect(std::move(o))`：把派生类对象 `o` 当作基类右值，调用基类的移动构造函数。
- 基类 `ProccableEffect` 的移动构造：
  ```cpp
  ProccableEffect(ProccableEffect&& o) noexcept
      : conditionz_(std::move(o.conditionz_)) {}
  ```
- 因为 `EffectSingle` 的基类和成员都只可移动，拷贝构造被删除，整个类成为 move-only。

`EffectWeightedGroup`、`EffectPrioritizedGroup`、`EffectCounter` 同理：

```cpp
EffectWeightedGroup(EffectWeightedGroup&& o) noexcept
    : ProccableEffect(std::move(o)),
      group_(std::move(o.group_)),
      total_(std::move(o.total_)) { }
```

### 9.5 `std::move` 的常见用法

```cpp
// 把 unique_ptr 放进容器
adders_.push_back(std::move(adder));

// 把派生类 unique_ptr 赋给基类 unique_ptr
pe = std::move(group);

// 把临时对象放进 vector
conditions.push_back(std::move(readCondition(cond)));
pairs.push_back(std::move(readEffectParamPair(node)));
effects.push_back(std::move(readProccableEffect(spNode)));

// 把整个 vector 转移走
friends_ = std::move(my_roles);
final_roles = std::move(role_result_);
```

注意：

- `std::move` 本身 **不移动任何东西**，它只是把表达式转换成右值引用，真正的移动发生在目标类型的移动构造/移动赋值中。
- 对 `const` 对象使用 `std::move` 得到 `const T&&`，通常无法调用移动构造，会退化成拷贝。
- 移动后的对象处于“有效但未指定”的状态，只能重新赋值或销毁，不能假设内容仍然存在。

### 9.6 返回值优化（RVO/NRVO）

```cpp
// src/BattleNetwork.cpp:284
return std::move(host);
```

这是反模式。C++17 起，返回纯右值（如 `std::make_unique<...>(...)`）保证 **复制省略**；返回具名局部变量时，编译器可以执行 **NRVO**（Named Return Value Optimization），直接在调用方空间构造对象。显式 `std::move` 会把表达式变成右值引用，可能阻止 NRVO，只能退而求其次调用移动构造。

推荐写法：

```cpp
return host;
```

同理，`getResults` 中：

```cpp
final_roles = std::move(role_result_);
```

这里 `role_result_` 是成员变量，不是局部变量，`std::move` 是合理的：确实想把内部 vector 的内容转移给调用方。

### 9.7 一个真实的移动构造 bug

`mod/BattleConfig.h:235-237`：

```cpp
EffectCounter(EffectCounter&& o) noexcept
    : ProccableEffect(std::move(o)),
      total_(std::move(o.total_)),
      add_(std::move(o.add_)),
      effectPairs_(std::move(o.effectPairs_)),
      counter_(counter_) { }
```

最后一个初始化 `counter_(counter_)` 很可能写错了。这里的 `counter_` 是 **正在构造的成员**，不是参数 `o.counter_`；用自己初始化自己是未定义行为（对 `std::unordered_map` 来说是拷贝构造一个尚未构造的对象）。

正确写法应是：

```cpp
counter_(std::move(o.counter_))
```

这是一个很好的例子：移动构造的成员初始化列表里，每个成员都应显式从 `o` 的对应成员移动，漏写 `o.` 不会报错，但语义完全错误。

---

## 10. Lambda、std::function 与回调

### 10.1 无捕获 Lambda 转函数指针

`src/Script.cpp` 里注册了一大批 Lua 函数：

```cpp
auto blank = [](lua_State* L) -> int
{
    return 0;
};

auto newTalk = [](lua_State* L) -> int
{
    std::vector<int> args(3);
    for (int i = 1; i < 3; i++)
    {
        args[i] = lua_tonumber(L, i + 1);
    }
    std::string str(lua_tostring(L, 1));
    Event::getInstance()->newTalk(str, args[1], args[2]);
    return 0;
};
lua_register(lua_state_, "newtalk", newTalk);
lua_register(lua_state_, "talk", newTalk);
```

要点：

- Lambda 的完整类型是一个编译器生成的匿名类，但 **无捕获 lambda** 定义了到函数指针的转换运算符。
- Lua 的 `lua_CFunction` 类型是 `int (*)(lua_State*)`，所以 `lua_register` 可以直接接收 `newTalk`。
- 这里写了 `-> int` 显式返回类型。即使省略，lambda 的返回类型也能由 `return 0;` 推导为 `int`；显式写出可读性更好，也避免了多个 `return` 语句类型不一致时的推导问题。
- 如果 lambda 捕获了局部变量（如 `[&]`、`[=]`），它就不再有函数指针转换，不能传给 `lua_register`。

### 10.2 捕获 `this` 的异步回调

`src/BattleNetwork.cpp:70-95`：

```cpp
void BattleNetwork::handshake(std::vector<RoleSave>&& my_roles, std::function<void(std::error_code err)> f)
{
    final_callback_ = f;
    friends_ = std::move(my_roles);
    resolver_.async_resolve(query_, [this](std::error_code err, asio::ip::tcp::resolver::iterator iter)
    {
        CALLBACK_ON_ERROR(err);
        asio::async_connect(socket_, iter, [this](const std::error_code err, asio::ip::tcp::resolver::iterator iter)
        {
            CALLBACK_ON_ERROR(err);
            nameSetup();
        });
    });
}
```

要点：

- `[this]` 捕获当前对象指针，异步回调稍后执行时通过 `this` 访问成员（`socket_`、`final_callback_` 等）。
- 两层嵌套的 lambda 都捕获 `this`，形成“回调链”：解析地址 → 建立连接 → 名字握手。
- **生命周期风险**：回调执行时 `BattleNetwork` 必须仍然存活。工程用析构函数 `io_context_.stop(); worker_.join();` 来保证线程退出后再销毁对象。如果对象先于回调销毁，`this` 悬空。
- `CALLBACK_ON_ERROR(err)` 宏：
  ```cpp
  #define CALLBACK_ON_ERROR(err) if (err) { final_callback_(err); return; }
  ```
  这里的 `return;` 返回的是 **当前 lambda**，不是外层函数。宏只能用在返回 `void` 的 lambda 中，否则语义会出错。

### 10.3 引用捕获 `[&]` 与递归 Lambda

`src/SuperMenuText.cpp:24-41`：

```cpp
std::function<bool(const std::string&, const std::string&)> match =
    [&](const std::string& text, const std::string& name) -> bool
{
    std::string pinyin = Hanz2Piny::hanz2pinyin(name);
    int p = 0;
    for (int i = 0; i < text.size(); i++)
    {
        int p1 = pinyin.find_first_of(text[i], p);
        if (p1 < 0)
        {
            return false;
        }
        p = p1 + 1;
    }
    return true;
};
setMatchFunction(match);
```

这里用 `[&]`，但函数体没有引用任何局部变量，所以实际上是一个空捕获 lambda；保存到 `matchFunc_` 成员后仍然安全。

同一文件里还有一段被注释掉的 **递归 lambda**：

```cpp
//std::function<void(const std::string& curStr, int idx)> comboGenerator =
//    [&](const std::string& curStr, int idx)
//{
//    if (idx == pys.size())
//    {
//        acceptables.push_back(curStr);
//        return;
//    }
//    comboGenerator(curStr + pys[idx][0], idx + 1);
//    comboGenerator(curStr + pys[idx], idx + 1);
//};
//comboGenerator("", 0);
```

为什么这里必须先用 `std::function` 声明？

- Lambda 在定义时，`comboGenerator` 这个名字还没有进入作用域，无法在 lambda 体内引用自己。
- 先把一个 `std::function` 变量声明出来，再赋值为捕获 `[&]` 的 lambda，lambda 体内就能通过引用捕获找到 `comboGenerator`，实现递归。
- 另一种现代写法是 **泛型递归 lambda**（C++14）：
  ```cpp
  auto comboGenerator = [&](auto&& self, const std::string& curStr, int idx) -> void
  {
      if (idx == pys.size()) { acceptables.push_back(curStr); return; }
      self(self, curStr + pys[idx][0], idx + 1);
      self(self, curStr + pys[idx], idx + 1);
  };
  comboGenerator(comboGenerator, "", 0);
  ```

### 10.4 `std::function` 成员：把行为注入对象

`src/DrawableOnCall.h:9-21`：

```cpp
class DrawableOnCall : public RunNode {
public:
    DrawableOnCall(std::function<void(DrawableOnCall*)> draw);
    virtual ~DrawableOnCall() = default;
    virtual void onEntrance() { if (entrance_) entrance_(); }
    void setEntrance(std::function<void()> en) { entrance_ = en; }
    void updateScreenWithID(int id);
    int getID();
    virtual void draw();

private:
    int id_;
    std::function<void(DrawableOnCall*)> draw_;
    std::function<void()> entrance_;
};
```

实现（`src/DrawableOnCall.cpp`）：

```cpp
DrawableOnCall::DrawableOnCall(std::function<void(DrawableOnCall*)> draw)
    : draw_(draw), id_(-1)
{
}

void DrawableOnCall::draw()
{
    draw_(this);
}
```

设计意图：

- 不需要为每一种“临时画面”写一个 `RunNode` 子类，只要传一个绘制函数即可。
- `draw_` 是类型擦除的：调用方可以传普通函数、无捕获 lambda、带捕获 lambda、`std::bind` 结果、函数对象。
- `draw_(this)` 把自身指针传回给回调，回调可以访问 `getID()`、`setExit()` 等接口。
- `std::function` 默认构造为空，`onEntrance` 中先检查 `if (entrance_)` 再调用，避免空调用异常。
- 代价：`std::function` 可能有堆分配和间接调用开销；对于每帧都调用的 `draw`，这比虚函数略慢，但代码量少很多。

使用示例（`src/BattleNetwork.cpp:337-350`）：

```cpp
auto f = [](DrawableOnCall* d)
{
    Font::getInstance()->draw("等待对方玩家连接...", 40, 30, 30, { 200, 200, 50, 255 });
};

bool ok = false;
auto waitThis = std::make_shared<DrawableOnCall>(f);
auto exit = [&waitThis, &ok](std::error_code err)
{
    fmt1::print("recv {}\n", err.message());
    ok = !err;
    waitThis->setExit(true);
};
waitThis->setEntrance([&net, &serializableRoles, exit]()
{
    net->handshake(std::move(serializableRoles), exit);
});

waitThis->run();
return ok;
```

要点：

- `f` 是无捕获 lambda，转换成 `std::function<void(DrawableOnCall*)>`。
- `exit` 捕获 `waitThis` 和 `ok` 的引用，保存到 `std::function<void(std::error_code)>`，再作为参数传给 `handshake`。
- `waitThis->setEntrance(...)` 的 lambda 捕获 `net`、`serializableRoles`、`exit`；其中 `exit` 是按值捕获的 `std::function` 副本。
- `serializableRoles` 被 `std::move` 进 `handshake`，如果 `onEntrance()` 被调用两次，第二次会传入一个已移走的 vector。这是“移动一次性”的潜在风险。
- `waitThis->run()` 是阻塞式事件循环；回调触发 `setExit(true)` 后循环退出。

### 10.5 `std::function` 作为策略/类型擦除

`mod/BattleConfig.h:79-90`：

```cpp
using BattleInfoFunc = std::function<int(const Role* character, const Magic* wg)>;

class Variable {
public:
    Variable(BattleInfoFunc func, VarTarget target = VarTarget::Self);
    int getVal(const Role* attacker, const Role* defender, const Magic* wg) const;

private:
    VarTarget target_;
    BattleInfoFunc func_;
};
```

配置解析时，根据 YAML 节点的种类构造不同的 lambda 并存入 `func_`：

```cpp
// mod/BattleMod.cpp:161-175
if (node.IsScalar()) {
    int v = node.as<int>();
    f = [v](const Role* character, const Magic* wg) {
        return v;
    };
}
else if (node["状态"]) {
    int statusID = node["状态"].as<int>();
    f = [this, statusID](const Role* character, const Magic* wg) {
        if (character == nullptr) return 0;
        return battleStatusManager_[character->ID].getBattleStatusVal(statusID);
    };
}
```

要点：

- 配置里的“变量”可能是常量、角色属性、状态值、武功威力……每种来源的计算方式不同，但对外都表现为 `int (const Role*, const Magic*)`。
- 用 `std::function` 把这个差异擦除，`Variable::getVal` 不需要 switch，也不需要虚函数类层次。
- 捕获 `[v]` 把配置常量存进闭包；捕获 `[this, statusID]` 把解析器指针和状态 id 存进闭包。
- 这是 **Strategy 模式的函数式写法**：比为每种变量写一个类更轻量，但闭包的生命周期要保证 `this` 仍然有效。

### 10.6 比较器 Lambda 与函数对象

排序（`src/BattleScene.cpp:623-639`）：

```cpp
std::sort(battle_roles_.begin(), battle_roles_.end(), [](Role* r1, Role* r2)
    {
        return std::make_tuple(r1->Speed, r1->ID, r1->X(), r1->Y()) >
               std::make_tuple(r2->Speed, r2->ID, r2->X(), r2->Y());
    });
```

把 lambda 存到变量再传（`src/Console.cpp:139-143`）：

```cpp
auto sort_bUIlding = [](DrawInfo& d1, DrawInfo& d2)
{
    return d1.index < d2.index;
};
std::sort(bUIlding_vec.begin(), bUIlding_vec.begin() + bUIlding_count, sort_bUIlding);
```

函数对象（`src/Scene.cpp:219-224`）：

```cpp
class Compare
{
public:
    bool operator()(PointAStar* point1, PointAStar* point2)
    {
        return point1->f > point2->f;
    }
};
```

要点：

- `std::sort` 的比较器必须满足 **严格弱序**：`comp(a,a)` 为 false，传递性成立。
- 函数对象可以访问 `PointAStar` 的私有成员 `f`，因为 `Compare` 是 `PointAStar` 的 **嵌套类**；嵌套类是其外围类的成员，拥有与成员函数相同的访问权限。
- `Compare::operator()` 没有写成 `const`。标准库通常要求比较器可复制且可调用，`std::priority_queue` 内部以非 const 方式调用，MSVC 能接受；更规范的写法是 `bool operator()(...) const`。

### 10.7 `std::greater` / `std::equal_to` 作为可调用对象

`mod/BattleMod.cpp:432-445`：

```cpp
ConditionOp opID = static_cast<ConditionOp>(node["对比"].as<int>());
std::function<bool(int, int)> op;
switch (opID) {
case ConditionOp::equal:              op = std::equal_to<int>();   break;
case ConditionOp::greater_than:       op = std::greater<int>();    break;
case ConditionOp::greater_than_equal: op = std::greater_equal<int>(); break;
}
return Condition(lhs, rhs, op);
```

`std::greater<int>` 是标准库提供的函数对象，`operator()` 返回 `a > b`。把它赋给 `std::function<bool(int,int)>`，就得到一个可配置的比较策略。

`Condition::check` 调用：

```cpp
bool BattleMod::Condition::check(const Role* attacker, const Role* defender, const Magic* wg) const
{
    return binOp_(left_.getVal(attacker, defender, wg),
                  right_.getVal(attacker, defender, wg));
}
```

---

## 11. STL 与现代标准库用法

### 11.1 `std::tuple` 的字典序比较

`src/BattleScene.cpp:623-639`：

```cpp
if (semi_real_ == 0)
{
    std::sort(battle_roles_.begin(), battle_roles_.end(), [](Role* r1, Role* r2)
        {
            return std::make_tuple(r1->Speed, r1->ID, r1->X(), r1->Y()) >
                   std::make_tuple(r2->Speed, r2->ID, r2->X(), r2->Y());
        });
}
else
{
    std::sort(battle_roles_.begin(), battle_roles_.end(), [](Role* r1, Role* r2)
        {
            return std::make_tuple(r1->Progress, r1->ID, r1->X(), r2->Y()) >
                   std::make_tuple(r2->Progress, r2->ID, r2->X(), r2->Y());
        });
}
```

`std::tuple` 的 `operator>` 按 **字典序** 比较：

1. 先比 `Speed`（或 `Progress`）；
2. 相等则比 `ID`；
3. 再相等比 `X`；
4. 最后比 `Y`。

这比手写多层 `if` 简洁得多。缺点是可读性略差，而且构造 tuple 有少量开销（通常会被内联优化掉）。

注意第二个分支里两个 tuple 的第四个元素都写成了 `r2->Y()`，这看起来像笔误：`Y` 没有起到区分作用。正确写法应为 `r1->Y()` 和 `r2->Y()`。

### 11.2 `std::array`：编译期固定大小

`src/BattleNetwork.h:108-109`：

```cpp
std::vector<std::array<unsigned char, VALSIZE>> validations_;
std::vector<std::array<unsigned char, VALSIZE>> op_validations_;
```

`src/BattleNetwork.cpp:65-68`：

```cpp
void BattleNetwork::addValidation(std::array<unsigned char, 32>&& bytes)
{
    validations_.push_back(std::move(bytes));
}
```

- `std::array<T, N>` 是聚合类型，大小在编译期确定，没有堆分配。
- 作为函数参数 `std::array<...>&&` 接收右值，再 `std::move` 进 vector。
- 与 C 数组相比，`std::array` 可以按值传递、可以比较、知道自己的大小。

### 11.3 `std::transform`：批量转换

`src/Application.cpp:179-181`：

```cpp
std::vector<short> indexData1(indexData.size());
std::transform(indexData.begin(), indexData.end(),
    indexData1.begin(), [](int n) { return -n; });
```

把 `indexData` 中每个元素取负，写入 `indexData1`。这是 **无捕获一元 lambda**，返回类型由 `return -n;` 推导为 `int`，再转换为 `short` 存入目标。

`src/Script.cpp:99`：

```cpp
std::transform(content.begin(), content.end(), content.begin(), ::tolower);
```

原地把脚本内容转成小写。`::tolower` 是 C 函数指针，签名为 `int(int)`，与 `std::transform` 的一元操作要求兼容。

注意：如果 `char` 是有符号类型且内容包含非 ASCII 字节（例如中文），传给 `::tolower` 可能是负值，属于未定义行为。更安全的写法是先转换为 `unsigned char`。

### 11.4 `std::accumulate`：带自定义操作的折叠

`mod/BattleMod.cpp:1074-1082`：

```cpp
void BattleMod::BattleModifier::showMagicNames(
    const std::vector<std::reference_wrapper<const std::string>>& names)
{
    if (names.empty()) return;

    std::string hugeStr = std::accumulate(
        std::next(names.begin()), names.end(), names[0].get(),
        [](std::string a, const std::string& b) {
            return a + " - " + b;
        });
```

要点：

- 初始值 `names[0].get()` 是 `const std::string&`，`std::accumulate` 的 `T` 按值推导为 `std::string`，所以初始值被拷贝。
- 从第二个元素开始（`std::next`）遍历，避免重复第一个。
- lambda 的第一个参数按值接收累加器，返回新的 `std::string`；每个元素都会产生一次字符串拼接。
- 这是函数式“fold”的典型写法。若要避免多次分配，可以先 `reserve` 或改用循环 `+=`。

### 11.5 `std::reference_wrapper`：可重新绑定的引用

`mod/BattleMod.cpp:44-55`：

```cpp
strPool_.reserve(baseNode["字符串个数"].as<int>());
strPool_.push_back("");

for (const auto& spNode : baseNode["特效"]) {
    assert(effects_.size() == spNode["编号"].as<int>());
    auto desc = PotConv::conv(spNode["说明"].as<std::string>(), "utf-8", "cp936");

    std::reference_wrapper<std::string> descRef(strPool_.front());
    if (!desc.empty()) {
        strPool_.push_back(desc);
        descRef = strPool_.back();
    }
    effects_.emplace_back(spNode["编号"].as<int>(), descRef);
}
```

为什么需要 `std::reference_wrapper`？

- `SpecialEffect` 的构造函数接收 `const std::string&`，并把引用存为成员：
  ```cpp
  class SpecialEffect {
  public:
      SpecialEffect(int id, const std::string& desc);
      const std::string& description;
      const int id;
  };
  ```
- 引用一旦初始化就不能重新绑定。如果先写 `std::string& descRef = strPool_.front();`，后面无法改成 `strPool_.back()`。
- `std::reference_wrapper<T>` 是一个“可拷贝、可赋值、可重新绑定”的引用包装器，赋值 `descRef = strPool_.back();` 是 **重新绑定**，不是修改字符串内容。
- 传给 `SpecialEffect` 时，`reference_wrapper<std::string>` 通过隐式转换 `operator T&()` 变成 `std::string&`，绑定到成员引用。

同样用于 `EffectParamPair`：

```cpp
// mod/BattleMod.cpp:447-455
std::reference_wrapper<std::string> displayRef(strPool_.front());
if (!display.empty()) {
    strPool_.push_back(display);
    displayRef = strPool_.back();
}
EffectParamPair epp(effects_[id], displayRef);
```

以及 `std::cref`：

```cpp
// mod/BattleMod.cpp:825-831
std::vector<std::reference_wrapper<const std::string>> names;
std::string mName(m->Name);
names.push_back(mName);
for (const auto& effect : effects) {
    if (!effect.description.empty())
        names.push_back(std::cref(effect.description));
}
```

`std::cref(x)` 返回 `reference_wrapper<const T>`，避免拷贝字符串，同时保持 const 正确性。

**生命周期陷阱**：

- `strPool_` 是 `std::vector<std::string>`。`push_back` 可能触发扩容，导致所有元素的地址变化，之前保存的引用全部悬空。
- 代码用 `strPool_.reserve(...)` 预先分配容量来缓解，但 `reserve` 的参数来自配置里的“字符串个数”，如果实际推入的字符串更多，仍会扩容。
- 更稳妥的做法是：
  - 用 `std::deque<std::string>`（插入不使已有元素引用失效）；
  - 或先收集所有字符串，再统一构建，避免边 push 边取引用；
  - 或直接按值存储 `std::string`（小字符串有 SSO，拷贝成本可接受）。

### 11.6 `std::pair<int&, int>`：把动画绑定到成员变量

`src/BattleScene.h:160-164`：

```cpp
virtual void showNumberAnimation(
    int delay = animation_delay_,          // 跑几次
    bool floating = true,                  // 文字是否悬浮
    const std::vector<std::pair<int&, int>>& animated_changes = {});  // 是否渐变某些变量
```

构造（`src/BattleScene.cpp:1291-1297`）：

```cpp
std::vector<std::pair<int&, int>> animated_changes;
for (int j = 0; j < multi_shows[i].size(); j++)
{
    battle_roles_[j]->Show = multi_shows[i][j];
    // 绑定，生命值和伤害值
    animated_changes.emplace_back(battle_roles_[j]->HP,
                                  -battle_roles_[j]->Show.BattleHurt);
}
```

这是相当少见的写法：`std::pair<T&, U>`。

- `pair` 的第一个成员是 `int&`，`emplace_back` 时绑定到 `Role::HP` 这个真实成员，而不是拷贝它的值。
- 后续动画循环通过 `p.first -= step;` 之类的操作，直接修改角色的 HP。
- `std::vector<std::pair<int&, int>>` 可以工作，因为 `pair<int&,int>` 可拷贝构造；拷贝 `pair` 时，引用成员仍然指向同一个 `int`，而不是重新绑定。
- 注意：`const std::vector<...>&` 的 const 只作用于 `pair` 对象本身，不会传播到引用成员。即使 `pair` 是 const 的，`p.first` 仍然是可以修改的 `int&`。这正是该技巧能工作的原因，也是容易让人误解的地方。
- 风险：`Role` 对象必须比 `animated_changes` 活得久；如果 `battle_roles_` 被清空或角色被销毁，引用悬空。
- 不能用 `resize` 预分配这种 vector，因为 `int&` 不能默认初始化；只能用 `emplace_back`/`push_back`。

### 11.7 `std::map` / `std::unordered_map`

`src/Save.h:88-91`：

```cpp
std::map<std::string, Role*> roles_by_name_;
std::map<std::string, Item*> items_by_name_;
std::map<std::string, Magic*> magics_by_name_;
std::map<std::string, SubMapInfo*> submap_infos_by_name_;
```

按名字索引对象，使用 `std::map`（红黑树）：

- 有序遍历；
- 节点地址稳定，保存的指针不会因插入而失效；
- 查找 `O(log n)`。

`src/Font.h:21-23`：

```cpp
std::map<uint32_t, std::map<int, BP_Texture*>> buffer_;   // 缓存画过的字体
std::unordered_map<std::string, std::string> t2s_buffer_; // 缓存繁转简结果
```

- 字体缓存需要按字符编码和字号查找，外层 `map` 的键是 `uint32_t`（Unicode 码点），内层是字号。
- 繁简转换缓存用 `unordered_map`，只关心平均 `O(1)` 查找，不关心顺序。

`mod/BattleConfig.h:295-296`：

```cpp
using Effects = std::vector<std::unique_ptr<ProccableEffect>>;
using EffectsTable = std::unordered_map<int, Effects>;
```

用 `unordered_map` 把“武功 id / 人物 id”映射到一组效果对象。

### 11.8 `std::priority_queue` 与自定义比较器

`src/Scene.cpp:203-235` 的 A* 寻路：

```cpp
struct PointAStar : public Point
{
    PointAStar() {}
    PointAStar(int _x, int _y) : Point(_x, _y) {}
    ~PointAStar() {}

private:
    int step = 0, f = 0;
    PointAStar* parent = nullptr;

public:
    void calF(int Fx, int Fy)
    {
        f = step + 2 * (abs(x - Fx) + abs(y - Fy));
    }
    PointAStar* getParent() { return parent; }
    void setParent(PointAStar* p)
    {
        parent = p;
        step = p->step + 1;
    }
    class Compare
    {
    public:
        bool operator()(PointAStar* point1, PointAStar* point2)
        {
            return point1->f > point2->f;
        }
    };
};

// ...
std::map<std::pair<int, int>, PointAStar> point_map;  // 关闭列表
Point dirs[4] = { { 1, 0 }, { 0, -1 }, { 0, 1 }, { -1, 0 } };
std::priority_queue<PointAStar*, std::vector<PointAStar*>, PointAStar::Compare> que;
```

要点：

- `std::priority_queue` 默认是 **大顶堆**；把比较器写成 `a->f > b->f`，就得到 **小顶堆**（`f` 最小的在堆顶）。
- 比较器是嵌套在 `PointAStar` 里的函数对象 `Compare`，它可以访问 `PointAStar` 的私有成员 `f`。
- `std::map<std::pair<int,int>, PointAStar>` 以坐标对为键；`std::map` 的节点在插入后地址稳定，所以堆里保存的 `PointAStar*` 不会因 map 扩容而失效。
- `point_map[{Mx, My}] = begin_point;` 使用 `operator[]` 默认构造一个 `PointAStar` 再赋值；`std::pair<int,int>` 作为 map 键依赖 `operator<` 的字典序。
- `PointAStar` 继承 `Point`（即 `Point_<int>`），复用了 `x/y/z` 和运算符。

### 11.9 `std::chrono` 与 `std::thread`

`src/Engine.h:180-181`：

```cpp
static void delay(double t)
{
    std::this_thread::sleep_for(std::chrono::nanoseconds(int64_t(t * 1e6)));
}

static double getTicks()
{
    return 1e-6 * std::chrono::time_point_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now()).time_since_epoch().count();
}
```

要点：

- `t` 的单位是毫秒，1 ms = `1e6` ns，所以 `t * 1e6` 得到纳秒数。
- `std::chrono::steady_clock` 是单调时钟，适合测量时间间隔，不受系统时间调整影响。
- `time_point_cast<nanoseconds>` 把时间点截断到纳秒精度，`.time_since_epoch().count()` 得到整数计数；乘以 `1e-6` 转回毫秒。
- 更规范的写法是 `std::chrono::duration_cast<std::chrono::milliseconds>(...).count()`，避免手写换算系数。

`src/BattleNetwork.h:40-48`：

```cpp
void asyncRun()
{
    worker_ = std::thread([this]
    {
        fmt1::print("spawning thread\n");
        io_context_.run();
        fmt1::print("threading is done\n");
    });
}
```

`src/BattleNetwork.h:31-38`：

```cpp
virtual ~BattleNetwork()
{
    io_context_.stop();
    if (worker_.joinable())
    {
        worker_.join();
    }
}
```

- `std::thread` 在构造时立即启动线程，lambda 捕获 `this`，在线程中运行 asio 的事件循环。
- 析构时先 `io_context_.stop()` 让 `run()` 返回，再 `join()` 等待线程结束，避免线程访问已销毁的对象。
- `std::thread` 析构时如果仍然 `joinable()`，会调用 `std::terminate`，所以必须 join 或 detach；这里选择 join。
- 如果 `asyncRun()` 从未调用，`worker_` 不可 join，`joinable()` 为 false，跳过 join 是安全的。

### 11.10 `std::random_device`

`src/BattleNetwork.cpp:162-166`：

```cpp
void BattleHost::getRandSeed()
{
    std::random_device device;
    seed_ = device();
    asio::async_write(socket_, asio::buffer(&seed_, sizeof(seed_)), ...);
}
```

- `std::random_device` 用于获取非确定性随机数（通常来自操作系统熵源）。
- 这里只取一个种子，随后通过 `seed_` 同步给客户端，保证双方战斗随机序列一致。
- 注意：某些平台的 `random_device` 可能是确定性的（固定种子），不适合安全用途；游戏同步场景足够。

### 11.11 `std::error_code`

`src/BattleNetwork.h:68`：

```cpp
bool getOpponentAction(
    SerializableBattleAction& action,
    std::function<void(std::error_code err, std::size_t bytes)> f);
```

`src/BattleNetwork.cpp:33-55`：

```cpp
asio::async_read(socket_, asio::buffer(&int_buf_, sizeof(int_buf_)),
    [this](std::error_code err, std::size_t bytes)
{
    CALLBACK_ON_ERROR(err);
    if (int_buf_ == 0)
    {
        err = std::make_error_code(std::errc::not_connected);
        CALLBACK_ON_ERROR(err);
    }
    // ...
});
```

- `std::error_code` 是“错误码 + 错误类别”的轻量值类型，不抛异常。
- `std::make_error_code(std::errc::not_connected)` 把标准错误枚举转成 `error_code`。
- 回调风格（continuation-passing）避免阻塞 UI 线程。

### 11.12 `std::memcpy` 与平凡可复制类型

`src/BattleNetwork.h:50-62`：

```cpp
struct SerializableBattleAction
{
    int Action;
    int MoveX, MoveY;
    int ActionX, ActionY;
    int magicID = 0;
    int itemID = -1;
    void print() { /* ... */ }
};
static_assert(sizeof(SerializableBattleAction) == 28, "introduced extra struct padding");
```

`src/BattleNetwork.cpp:310-313`：

```cpp
RoleSave me;
std::memcpy(&me, r, sizeof(me));
serializableRoles.push_back(me);
```

- `SerializableBattleAction` 只含 `int`，没有虚函数、没有指针，是 **平凡可复制**（trivially copyable）类型，可以安全地按字节发送。
- `static_assert(sizeof(...) == 28)` 在编译期检查没有额外的填充字节；7 个 `int` 正好 28 字节。如果以后加字段或改变对齐，编译会失败。
- `std::memcpy(&me, r, sizeof(me))` 把 `Role`（派生自 `RoleSave`）的基类部分拷贝到 `RoleSave`。这依赖基类子对象位于派生对象起始地址、且 `RoleSave` 是标准布局，属于 ABI 相关的做法。
- 网络传输还隐含了 **字节序** 假设：双方必须都是小端（x86/ARM 常见），否则需要对整数做字节序转换。

### 11.13 `union` 类型双关

`src/ParticleSystem.cpp:48-62`：

```cpp
inline static float RANDOM_M11(unsigned int* seed)
{
    *seed = *seed * 134775813 + 1;
    union
    {
        uint32_t d;
        float f;
    } u;
    u.d = (((uint32_t)(*seed) & 0x7fff) << 8) | 0x40000000;
    return u.f - 3.0f;
}
```

- 这是 ejoy2d 风格的快速随机数：先算出 32 位整数，把它的位模式解释成 `float`。
- 在标准 C++ 中，**读取 union 的非活跃成员是未定义行为**（虽然大多数编译器按预期工作，GCC/Clang 支持类型双关作为扩展）。
- C++20 提供了 `std::bit_cast<float>(u.d)`，语义明确、无 UB，且通常编译成同样的指令：
  ```cpp
  return std::bit_cast<float>(u.d) - 3.0f;
  ```
- 这里的位运算构造出指数位 `0x40000000` 附近的值，使 `u.f` 落在 `[1,3)` 区间，再减 3 得到 `[-2,0)` 的随机数。

### 11.14 `reinterpret_cast` 与二进制文件

`src/Application.cpp:177-187`：

```cpp
std::vector<short> indexData1(indexData.size());
std::transform(indexData.begin(), indexData.end(),
    indexData1.begin(), [](int n) { return -n; });

// 1. 将 vector<short> 转为 string（二进制形式）
const char* byteData = reinterpret_cast<const char*>(indexData1.data());
size_t byteSize = indexData1.size() * sizeof(short);
std::string binaryStr(byteData, byteSize);

// 2. 将 string 写入 .ka 文件（二进制模式）
std::ofstream outFile("index.ka", std::ios::binary);
if (outFile) {
    outFile.write(binaryStr.data(), binaryStr.size());
    outFile.close();
}
```

要点：

- `reinterpret_cast<const char*>(ptr)` 把 `short*` 重新解释为字节指针。
- 标准允许通过 `char`/`unsigned char`/`std::byte` 访问任意对象的字节表示（严格别名规则对字符类型有豁免），所以这是合法的。
- `std::string(byteData, byteSize)` 会复制这些字节，得到一个二进制字符串。
- 写出时用 `std::ios::binary`，避免 Windows 文本模式把 `\n` 转成 `\r\n`。
- 这段代码只适合本机使用：`short` 的大小、字节序、对齐都依赖平台。若要跨平台，应显式序列化（例如写入 `int16_t` 并按小端排列）。

---

## 12. 面向对象与多态

### 12.1 纯虚接口 + `override` + 虚析构

`src/BattleNetwork.h:23-110` 定义抽象基类：

```cpp
class BattleNetwork
{
public:
    virtual ~BattleNetwork()
    {
        io_context_.stop();
        if (worker_.joinable())
        {
            worker_.join();
        }
    }

    virtual void getResults(unsigned int& seed, int& friends, std::vector<RoleSave>& final_roles);

protected:
    virtual void getRandSeed() = 0;
    virtual void waitConnection() = 0;
    virtual void rDataHandshake() = 0;
    virtual void validate();
};
```

派生类：

```cpp
class BattleHost : public BattleNetwork
{
public:
    BattleHost(const std::string& strID, const std::string& port);

protected:
    void waitConnection() override;
    void getRandSeed() override;
    void rDataHandshake() override;
};

class BattleClient : public BattleNetwork
{
public:
    static const int GO = 42;
    BattleClient(const std::string& strID, const std::string& port);

protected:
    void waitConnection() override;
    void getRandSeed() override;
    void rDataHandshake() override;

    int go_ = GO;
};
```

要点：

- `= 0` 声明 **纯虚函数**，`BattleNetwork` 不能直接实例化，只能作为接口。
- 派生类用 `override` 明确表示“我在重写基类虚函数”。如果签名写错（例如漏了 `const`、参数类型不一致），编译器会报错，而不是悄悄定义一个新函数。
- 基类析构函数必须是 `virtual`，否则通过 `unique_ptr<BattleNetwork>` 删除 `BattleHost` 时不会调用派生类析构。
- 基类析构函数有函数体（停止线程），不是 `= default`，因为需要在销毁前做清理。

### 12.2 虚函数钩子 + 非虚接口

`src/RunNode.h:168-176`：

```cpp
virtual void backRun() {}                  // 节点在 root 中就运行
virtual void draw() {}                     // 如何画本节点
virtual void dealEvent(BP_Event& e) {}     // 处理事件
virtual void dealEvent2(BP_Event& e) {}    // 动画模式也执行
virtual void onEntrance() {}               // 进入本节点
virtual void onExit() {}                   // 离开本节点
virtual void onPressedOK() {}              // 按下回车/左键
virtual void onPressedCancel() {}          // 按下 ESC/右键
```

`RunNode::run` 是非虚函数，它定义了固定流程：

```cpp
onEntrance();
while (true)
{
    dealEventSelfChilds(true);
    drawAll();
    checkFrame();
    present();
}
onExit();
```

子类只重写自己关心的钩子，不控制主循环。这是 **模板方法模式**（Template Method），也接近 **非虚接口（NVI）**：公共流程在基类，变化点在虚函数。

`src/DrawableOnCall.h:12-17` 是一个极简子类：

```cpp
virtual ~DrawableOnCall() = default;
virtual void onEntrance() { if (entrance_) entrance_(); }
virtual void draw();
```

`src/TextBox.cpp` 等子类则重写 `draw`、`dealEvent`、`onPressedOK` 等。

### 12.3 `dynamic_cast`：运行时向下转型

`src/Event.cpp:131`：

```cpp
subscene_ = dynamic_cast<SubScene*>(subscene);
```

`subscene` 是 `RunNode*`，`SubScene` 是 `RunNode` 的派生类：

- 如果 `subscene` 实际指向 `SubScene` 对象，转换成功，返回有效指针；
- 如果指向其他类型的 `RunNode`，返回 `nullptr`；
- 如果 `subscene` 本身是 `nullptr`，返回 `nullptr`。

`dynamic_cast` 要求类型是 **多态类型**（至少有一个虚函数），并且需要 RTTI 开启。工程使用它来做“这个场景是不是子场景”的运行时判断，比 `static_cast` 安全。

`src/KYS2Event.cpp:155-162` 同时用了多次：

```cpp
subscene_ = dynamic_cast<KYS2SubScene*>(subscene);
battle_subscene_ = dynamic_cast<KYS2BattleSceneTBG*>(subscene);
```

### 12.4 `enum class`：强类型枚举

`src/Types.h:99-120`：

```cpp
enum class ActType_t : int
{
    None = -1,
    Medcine,
    Fist,
    Sword,
    Knife,
    Unusual,
};

enum class OperationType_t : int
{
    None = -1,
    Light,
    Heavy,
    Long,
    Slash,
    Item,
};

using AT = ActType_t;
using OT = OperationType_t;
```

要点：

- `enum class`（C++11 作用域枚举）的枚举值 **不会隐式转换为 int**，也不会污染外围作用域：
  ```cpp
  ActType_t t = ActType_t::Fist;   // 必须写全名
  // int i = t;                    // 错误
  int i = static_cast<int>(t);     // 显式转换
  ```
- `: int` 指定底层类型，保证大小和 ABI 稳定，也允许前置声明。
- `using AT = ActType_t;` 起短别名，减少书写量。

`src/Object.h`：

```cpp
enum class ObjectMaterial
{
    Water,
    Wood,
    Stone,
};

class Object
{
public:
    ObjectMaterial material_ = ObjectMaterial::Stone;
};
```

`src/ParticleSystem.h:119-123`：

```cpp
class ParticleSystem : public RunNode
{
public:
    enum class Mode
    {
        GRAVITY,
        RADIUS,
    };
```

嵌套 `enum class` 常用于“类内部的模式/状态”，避免命名冲突。

### 12.5 旧式 `enum` 仍然大量存在

`src/Types.h:73-97`：

```cpp
enum
{
    SUBMAP_COORD_COUNT = 64,
    SUBMAP_LAYER_COUNT = 6,
    MAINMAP_COORD_COUNT = 480,
    SUBMAP_EVENT_COUNT = 200,
    ITEM_IN_BAG_COUNT = 1000,
    TEAMMATE_COUNT = 6,
    SCENE_MAX_BUTTON_COUNT = 8
};
```

这些是 **匿名枚举**，作用是定义编译期整数常量：

- 可以直接作为数组大小：`SubMapEvent events_[SUBMAP_EVENT_COUNT];`
- 可以隐式转换为 `int`，方便在旧式接口中使用。
- 不需要像 `static const int` 那样在类外提供定义（C++17 的 `inline static constexpr` 也可以，但这里是 C++11 风格）。

`src/RunNode.h:116-130` 也用了旧式 `enum State`、`enum Direct`，因为状态值要与 `int` 互相转换：

```cpp
enum State
{
    NodeNormal,
    NodePass,
    NodePress,
};

enum Direct
{
    DIrectNone,
    DirectLeft,
    DirectUp,
    DirectRight,
    DirectDown,
};

int state_ = NodeNormal;
int getState() { return state_; }
void setState(int s) { state_ = s; }
```

### 12.6 `enum class` 与配置整数互转

`mod/BattleConfig.h:70-77`：

```cpp
enum class VarType {
    CharOrBase = 0,
    Battle = 1,
};

enum class VarTarget {
    Self = 0,
    Other = 1,
};
```

`mod/BattleMod.cpp`：

```cpp
target = static_cast<VarTarget>(targetNode.as<int>());
ProcProbability prob = static_cast<ProcProbability>(probType);
ConditionOp opID = static_cast<ConditionOp>(node["对比"].as<int>());
```

- YAML 中存的是整数，读出来后用 `static_cast` 转成 `enum class`。
- 这种转换 **不检查范围**：如果配置写了 99，会得到一个无效枚举值，后续 `switch` 可能没有匹配分支。更安全的做法是先校验范围，或使用 `std::optional`/异常。

`src/KYS2BattleScene.h:52-55`：

```cpp
void setBattleState(int s) {
    s_ = static_cast<BATTLE_STATE>(s);
}
```

同样是“外部整数 → 内部强类型枚举”的边界转换。

### 12.7 用继承复用存档结构

`src/Types.h:125-152`：

```cpp
struct RoleSave
{
    int ID;
    int HeadID, IncLife, UnUse;
    char Name[20], Nick[20];
    // ...
};

struct Role : public RoleSave
{
    int Team = 0;
    int FaceTowards = 0, Dead = 0, Step = 0;
    // ...
};
```

- `RoleSave` 是“存档中的角色数据”，字段布局与旧版存档二进制格式一致。
- `Role` 继承 `RoleSave`，在存档字段之后追加运行时字段（队伍、朝向、位置、速度等）。
- 这种设计让 `Role*` 可以传给需要 `RoleSave*` 的序列化/网络函数，子对象布局在开头，便于 `memcpy`。
- 代价是 **继承用于数据布局复用**，而不是行为多态；`RoleSave` 没有虚函数，`Role` 也不是多态类型。`dynamic_cast` 在这里不适用。

### 12.8 `friend class`

`src/TextureManager.h:42-55`：

```cpp
struct TextureGroup
{
    friend class TextureManager;

public:
    std::vector<Texture*> group_;
    int inited_ = 0;
    GroupInfo info_;
    std::string getFileContent(const std::string& filename);

protected:
    void init(const std::string& path, int load_from_path, int load_all);
};
```

- `TextureGroup::init` 是 `protected`，正常情况下只有子类能调用。
- `friend class TextureManager;` 让 `TextureManager` 可以访问 `TextureGroup` 的 protected/private 成员，直接调用 `init`。
- 这表示“管理器负责初始化，外部只读”，是一种受控的封装。

### 12.9 多继承

工程中没有使用多继承（除了“派生类 → 单个基类”），也没有虚继承/菱形继承。`RunNode` 的继承树是单继承，`BattleNetwork` 也是单继承。这降低了对象布局和 `dynamic_cast` 的复杂度。

---

## 13. 单例与常见设计模式

### 13.1 Meyers Singleton：函数内静态对象

工程中大量使用同一种单例写法：

```cpp
// src/Event.h:19-23
static Event* getInstance()
{
    static Event e;
    return &e;
}
```

```cpp
// src/Save.h:47-51
static Save* getInstance()
{
    static Save s;
    return &s;
}
```

```cpp
// src/Script.h:20-24
static Script* getInstance()
{
    static Script s;
    return &s;
}
```

```cpp
// src/Font.h:28-32
static Font* getInstance()
{
    static Font f;
    return &f;
}
```

```cpp
// src/GameUtil.h:14-18
static GameUtil* getInstance()
{
    static GameUtil gu;
    return &gu;
}
```

要点：

- 这是 **Meyers Singleton**：把静态局部变量放在 `getInstance()` 内部。
- C++11 起，函数内静态局部变量的初始化是 **线程安全** 的（编译器插入 guard），不需要手写锁。
- 析构在程序退出时自动执行，顺序与构造相反。
- 这些类的构造函数通常是 `private`，防止外部创建：
  ```cpp
  class Event
  {
  private:
      Event();
      virtual ~Event();
  public:
      static Event* getInstance() { static Event e; return &e; }
  };
  ```
  静态局部对象在成员函数内部构造，因此可以访问私有构造函数。
- 返回裸指针而不是引用，调用处统一写 `Xxx::getInstance()->method()`。
- 没有显式删除拷贝构造/赋值。虽然外部无法默认构造，但理论上可以通过 `Event e2(*Event::getInstance());` 复制（如果拷贝构造可访问）。更严谨的写法是：
  ```cpp
  Event(const Event&) = delete;
  Event& operator=(const Event&) = delete;
  ```

`GameUtil` 还继承自 `INIReaderNormal`：

```cpp
class GameUtil : public INIReaderNormal
{
private:
    GameUtil();
    ~GameUtil();
public:
    static GameUtil* getInstance() { static GameUtil gu; return &gu; }
    // ...
};
```

构造函数加载 `config/kysmod.ini`，析构函数保存配置，单例的构造/析构时机正好承担了“加载/保存”的职责。

### 13.2 函数内静态对象作为全局缓存

`src/GameUtil.h:20-36`：

```cpp
static const std::string& VERSION()
{
    static std::string v = "";
    return v;
}

static std::string& PATH()
{
    static std::string s = "../game/";
    return s;
}
```

- `VERSION()` 返回 `const&`，调用方不能修改版本号。
- `PATH()` 返回非 const 引用，调用方可以修改全局游戏路径（例如从命令行参数设置）。
- 返回函数内静态对象的引用，生命周期贯穿整个程序，避免了全局变量的初始化顺序问题（static initialization order fiasco）。
- `Role::getMaxValue()`、`Role::level_up_list()` 也用同样手法：
  ```cpp
  static Role* getMaxValue()
  {
      static Role max_role_value;
      return &max_role_value;
  }
  static std::vector<int>& level_up_list()
  {
      static std::vector<int> list;
      return list;
  }
  ```

### 13.3 组合模式：`RunNode` 场景树

`RunNode` 是典型的 **组合模式（Composite）**：

- 叶子节点：按钮、文本框、图片等；
- 容器节点：场景、菜单、窗口；
- 统一接口：`draw()`、`dealEvent()`、`run()`、`addChild()`；
- 客户端不需要区分“单个对象”和“对象组合”。

关键代码：

```cpp
class RunNode : public std::enable_shared_from_this<RunNode>
{
protected:
    std::vector<std::shared_ptr<RunNode>> childs_;
public:
    void addChild(std::shared_ptr<RunNode> element);
    template <typename T>
    std::shared_ptr<T> addChild()
    {
        auto p = std::make_shared<T>();
        addChild(p);
        return p;
    }
    void drawAll();          // 递归绘制自己和子节点
    void dealEventSelfChilds(bool check_event = false);
};
```

`RunNode::drawAll()` 会遍历 `root_`（或 `childs_`）并对每个节点调用虚函数 `draw()`，形成递归渲染。

### 13.4 工厂模式：`BattleNetworkFactory`

```cpp
class BattleNetworkFactory
{
public:
    static std::unique_ptr<BattleNetwork> MakeHost(const std::string& id);
    static std::unique_ptr<BattleNetwork> MakeClient(const std::string& id);
};
```

调用方只依赖抽象基类 `BattleNetwork`，不关心具体是 `BattleHost` 还是 `BattleClient`。新增网络类型时只需增加一个派生类和工厂分支，客户端代码不变。

### 13.5 策略模式：`Adder` 与 `std::function`

`mod/BattleConfig.h:95-121`：

```cpp
class Adder {
public:
    virtual int getVal(const Role* attacker, const Role* defender, const Magic* wg) const = 0;
    virtual ~Adder() = default;
};

class RandomAdder : public Adder {
public:
    RandomAdder(int min, int max);
    RandomAdder(std::vector<int>&& items);
    int getVal(const Role* attacker, const Role* defender, const Magic* wg) const override;
private:
    int min_;
    int max_;
    std::vector<int> items_;
};

class LinearAdder : public Adder {
public:
    LinearAdder(double k, Variable&& v);
    int getVal(const Role* attacker, const Role* defender, const Magic* wg) const override;
private:
    double k_;
    Variable v_;
};
```

- `Adder` 是策略接口，`RandomAdder`、`LinearAdder` 是具体策略。
- `VariableParam` 持有 `std::vector<std::unique_ptr<Adder>>`，在运行时组合多个策略：
  ```cpp
  int VariableParam::getVal(...) const
  {
      int sum = base_;
      for (const auto& adder : adders_) {
          sum += adder->getVal(attacker, defender, wg);
      }
      return sum;
  }
  ```
- 这里用虚函数实现策略，因为策略有状态（随机范围、线性系数）且需要多态容器；`Variable` 则用 `std::function` 实现更轻量的策略。

### 13.6 解释器模式：事件指令虚拟机

`Event::callEvent` 是一个小型 **解释器**：

- 输入：`std::vector<int> e`（指令流）；
- 指令指针：`int i`；
- 指令集：`switch (e[i])` 的 `case`；
- 操作数：`e[i+1]`、`e[i+2]`……；
- 控制流：`bool` 指令根据返回值修改 `i`，实现条件跳转；
- 脚本模式：`use_script_` 为真时改走 Lua。

`runner` 模板负责“取操作数 + 调用 + 推进指针”，`REGISTER_INSTRUCT` 宏负责“opcode → 函数”的映射。这是把 **元编程** 和 **解释器模式** 结合的典型案例。

### 13.7 回调/观察者：`DrawableOnCall`

`DrawableOnCall` 把“绘制行为”作为 `std::function` 注入，避免为每个临时界面写子类。它可以看作轻量级的 **观察者/策略**：

- 观察者：UI 节点在绘制时通知回调；
- 策略：回调决定具体画什么；
- 生命周期：节点由 `shared_ptr` 管理，回调捕获外部状态时需要保证这些状态活得够久。

### 13.8 RAII

工程中也有 RAII 的例子：

- `std::unique_ptr` / `std::shared_ptr` 自动释放；
- `MapSquare` 析构函数 `delete[] data_`；
- `Script` 析构函数 `lua_close(lua_state_)`：
  ```cpp
  Script::~Script()
  {
      lua_close(lua_state_);
  }
  ```
- `BattleNetwork` 析构函数停止并 join 线程；
- `Texture` / `TextureManager` 管理 SDL 纹理。

`MapSquare` 是“半个 RAII”：它管理资源，但没有禁用拷贝，存在 double free 风险（见第 17 节）。

### 13.9 条件编译下的 RAII：自定义 `mutex`

`src/Engine.h:406-419`：

```cpp
// mingw无std::mutex
#ifdef __MINGW32__
class mutex
{
private:
    SDL_mutex* _mutex;

public:
    mutex() { _mutex = SDL_CreateMutex(); }
    ~mutex() { SDL_DestroyMutex(_mutex); }
    int lock() { return SDL_LockMutex(_mutex); }
    int unlock() { return SDL_UnlockMutex(_mutex); }
};
#endif
```

要点：

- 在 MinGW 环境下，标准库的 `std::mutex` 可能不可用（取决于工具链配置），工程用 SDL 的互斥量实现了一个同名的替代类。
- 类本身用 RAII 管理 `SDL_mutex*`：构造时创建，析构时销毁。
- 但它 **不是** scoped lock：`lock()`/`unlock()` 需要手动配对，不具备 `std::lock_guard` 的异常安全。更完整的写法是再提供一个 `lock_guard` 包装，在析构时自动 `unlock()`。
- 当前工程中并没有实际调用这个类，属于“为可移植性预留的适配层”。

---

## 14. 预处理宏与条件编译

### 14.1 字符串化与 token 粘贴

字符串化：

```cpp
#define REGISTER_INSTRUCT(code, function) \
    { \
    case (code): \
        fmt1::print("{} ", #function); \
        runner(&Event::function, this, e, i); \
        break; \
    }
```

`#function` 把宏参数变成字符串字面量。例如 `REGISTER_INSTRUCT(1, oldTalk)` 展开为 `fmt1::print("{} ", "oldTalk");`。

Token 粘贴：

```cpp
// src/RunNode.h:8
#define CONNECT(a, b) a##b
```

`a##b` 把两个 token 拼接成一个。例如 `CONNECT(foo, Bar)` → `fooBar`。工程中只定义了这个宏，没有实际使用；它常用于生成唯一标识符或把前缀和名字拼成函数名。

### 14.2 宏生成 switch 分支

`src/Event.cpp` 中的 `REGISTER_INSTRUCT` 是“宏生成代码”的典型：

```cpp
switch (e[i])
{
    REGISTER_INSTRUCT(-1, forceExit);
    REGISTER_INSTRUCT(1, oldTalk);
    REGISTER_INSTRUCT(2, addItem);
    // ...
}
```

优点：

- 每条指令一行，新增指令成本极低；
- opcode、函数名、日志字符串三者保持一致；
- 参数个数由模板自动推导，不会手写错。

缺点：

- 宏展开后的代码对调试器不友好；
- 宏参数没有类型检查；
- 如果函数名写错，错误信息会指向 `&Event::xxx`，可读性一般。

### 14.3 宏生成 Lua 注册代码

`src/Script.cpp` 的 `REGISTER_INSTRUCT_ALIAS` 更进一步：宏体里定义 lambda、计算参数个数、注册到 Lua。

```cpp
#define REGISTER_INSTRUCT_ALIAS(name, function) \
    { \
        auto function = [](lua_State* L) -> int \
        { \
            if (Event::getInstance()->isExiting()) { return 0; } \
            constexpr std::size_t arg_count = \
                arg_counter<decltype(&Event::function), Event>::value; \
            std::array<int, arg_count> args; \
            for (int i = 0; i < arg_count; i++) \
            { \
                args[i] = lua_tonumber1(L, i + 1); \
            } \
            return runner(&Event::function, Event::getInstance(), args, L); \
        }; \
        std::string name_str = name; \
        std::transform(name_str.begin(), name_str.end(), \
                       name_str.begin(), ::tolower); \
        lua_register(lua_state_, name_str.c_str(), function); \
    }
```

这里 `function` 既是宏参数名，也是 lambda 的变量名。展开后：

```cpp
{
    auto oldTalk = [](lua_State* L) -> int
    {
        constexpr std::size_t arg_count =
            arg_counter<decltype(&Event::oldTalk), Event>::value;
        std::array<int, arg_count> args;
        // ...
        return runner(&Event::oldTalk, Event::getInstance(), args, L);
    };
    std::string name_str = "oldTalk";
    std::transform(name_str.begin(), name_str.end(), name_str.begin(), ::tolower);
    lua_register(lua_state_, name_str.c_str(), oldTalk);
}
```

注意：`REGISTER_INSTRUCT(oldTalk)` 中的 `oldTalk` 会被 `#function` 字符串化，同时又被拼接成 `&Event::oldTalk` 和局部变量名 `oldTalk`。这是宏的“多用途参数”，紧凑但需要小心命名冲突。

### 14.4 条件编译：有网络 / 无网络两套实现

`src/BattleNetwork.h:3-5`：

```cpp
#ifdef WITH_NETWORK
#include "asio.hpp"
#endif
```

真实实现包在 `#ifdef WITH_NETWORK` 中（第 22-146 行），`#else` 分支提供同签名的空实现（第 147-176 行）：

```cpp
#else
// 假的 Network
class BattleNetwork
{
public:
    static const std::size_t VALSIZE = 32;

    struct SerializableBattleAction
    {
        int Action;
        int MoveX, MoveY;
        int ActionX, ActionY;
        int magicID = 0;
        int itemID = -1;
        void print() {}
    };

    bool sendMyAction(const BattleNetwork::SerializableBattleAction& action) { return false; }
    bool getOpponentAction(
        BattleNetwork::SerializableBattleAction& action,
        std::function<void(std::error_code err, std::size_t bytes)> f) { return false; }
    bool isHost() { return false; }
    void addValidation(std::array<unsigned char, VALSIZE>&& bytes) {}
    void handshake(std::vector<RoleSave>&& my_roles,
                   std::function<void(std::error_code err)> f) {}
    virtual void getResults(unsigned int& seed, int& friends,
                            std::vector<RoleSave>& final_roles) {}

    // 注意：没有定义 BattleHost / BattleClient
};

class BattleNetworkFactory
{
public:
    static std::unique_ptr<BattleNetwork> MakeHost(const std::string& id) { return nullptr; }
    static std::unique_ptr<BattleNetwork> MakeClient(const std::string& id) { return nullptr; }
};
#endif
```

要点：

- 这是 **编译期接口替换**：调用方（`BattleScene`、`Console`）只写一次代码，编译时根据宏选择真实或空实现。
- `#else` 版本的 `BattleNetwork` 不是抽象类，`getResults` 有默认空实现，`MakeHost` 返回 `nullptr`。调用方需要检查空指针。
- 因为 `MakeHost` 永远返回 `nullptr`，`unique_ptr<BattleNetwork>` 不会真正持有派生类对象，所以假实现没有虚析构也不会出问题。
- 条件编译的缺点是：两套实现必须保持接口同步，否则一边能编译、另一边报错。工程通过“同一头文件、同一组签名”来约束。

其他条件编译：

```cpp
// src/Engine.h
#if defined(_WIN32) && defined(WITH_SMALLPOT)
#include "PotDll.h"
#endif
```

用于 Windows 下可选的视频播放库。

### 14.5 `#pragma once`

几乎所有头文件都用：

```cpp
#pragma once
```

这是非标准但被所有主流编译器支持的“头文件只包含一次”机制，比传统的 `#ifndef` 守卫更简洁。

### 14.6 宏中的 `do { ... } while (0)`

工程中的宏大多用 `{ ... }` 包裹：

```cpp
#define CALLBACK_ON_ERROR(err) if (err) { final_callback_(err); return; }
```

这种写法在 `if/else` 中可能出问题：

```cpp
if (cond)
    CALLBACK_ON_ERROR(err);
else
    ...
```

展开后 `else` 会与宏内部的 `if` 配对，产生“悬垂 else”。更安全的写法是：

```cpp
#define CALLBACK_ON_ERROR(err) \
    do { if (err) { final_callback_(err); return; } } while (0)
```

工程中该宏只用在 lambda 体内且没有紧跟 `else`，所以暂时没有触发问题。

---

## 15. 底层技巧：二进制布局、类型双关与手动内存

### 15.1 直接按字节读取游戏数据

`src/Event.cpp:88-99`：

```cpp
for (int i = 0; i < offset.size(); i++)
{
    kdef_[i].resize(length[i] / sizeof(int16_t), -1);
    for (int k = 0; k < length[i] / sizeof(int16_t); k++)
    {
        kdef_[i][k] = *(int16_t*)(kdef.data() + offset[i] + k * 2);
    }
}
```

要点：

- `kdef` 是 `std::string`（`GrpIdxFile::getIdxContent` 的返回值），`kdef.data()` 返回底层字节指针。
- `kdef.data() + offset[i] + k * 2` 定位到第 `k` 个 16 位整数。
- `*(int16_t*)` 把字节指针重新解释为 `int16_t*` 并解引用。
- 这假设：
  - 数据是小端；
  - `int16_t` 对齐要求不高于 2 字节；
  - 缓冲区足够长；
  - 没有严格别名问题（从 `char*` 转 `int16_t*` 读取，理论上违反严格别名，但 MSVC/GCC 在实践中有扩展）。
- 更安全的写法：
  ```cpp
  int16_t v;
  std::memcpy(&v, kdef.data() + offset[i] + k * 2, sizeof(v));
  ```
  `memcpy` 对未对齐访问和严格别名都更友好，编译器通常会优化成一条 load。

### 15.2 手动管理内存：`MapSquare`

```cpp
template <typename T>
struct MapSquare
{
    ~MapSquare()
    {
        if (data_) { delete[] data_; }
    }

    void resize(int x)
    {
        if (data_) { delete[] data_; }
        data_ = new T[x * x];
        line_ = x;
    }

private:
    T* data_ = nullptr;
    int line_ = 0;
};
```

这是一个“自己管理动态数组”的容器：

- `new T[x * x]` 分配；
- `delete[] data_` 释放；
- `resize` 先释放旧内存，再分配新内存，**不保留原数据**；
- 没有拷贝构造/赋值，默认的浅拷贝会导致两个对象共享 `data_`，析构时 double free。

现代写法可以用 `std::vector<T> data_` 替代：

```cpp
template <typename T>
struct MapSquare
{
    void resize(int x)
    {
        line_ = x;
        data_.assign(x * x, T{});
    }
    T& data(int x, int y) { return data_[x + line_ * y]; }
private:
    std::vector<T> data_;
    int line_ = 0;
};
```

这样自动获得拷贝、移动、异常安全和 RAII，不需要手写析构。

### 15.3 `static_assert` 校验布局

`src/BattleNetwork.h:62`：

```cpp
static_assert(sizeof(SerializableBattleAction) == 28, "introduced extra struct padding");
```

`src/BattleNetwork.cpp:313-314`：

```cpp
static_assert(BattleNetwork::VALSIZE == picosha2::k_digest_size,
              "validation size mismatch");
```

要点：

- `static_assert` 是编译期断言，条件必须是常量表达式。
- 第一个断言防止结构体因为新增字段或对齐变化而产生额外 padding，破坏网络协议。
- 第二个断言确保版本校验缓冲区大小与 SHA-256 摘要长度一致（32 字节）。
- 第二个参数是 C++11 起要求的错误消息字符串（C++17 起可省略）。

### 15.4 `std::memcpy` 与对象表示

`src/BattleNetwork.cpp:316-331`：

```cpp
std::array<unsigned char, BattleNetwork::VALSIZE> version = { 0 };
std::string verStr(GameUtil::VERSION());
if (verStr.size() > BattleNetwork::VALSIZE)
{
    return false;
}
std::memcpy(&version[0], &verStr[0], verStr.size());
net->addValidation(std::move(version));

const auto MagicSize = sizeof(MagicSave);
std::vector<unsigned char> magicByteArr(
    Save::getInstance()->getMagics().size() * MagicSize);
int idx = 0;
for (auto magic : Save::getInstance()->getMagics())
{
    std::memcpy(&magicByteArr[idx * MagicSize], magic, MagicSize);
    idx += 1;
}
```

- 把字符串内容和 `MagicSave` 结构体按字节拷进缓冲区。
- `MagicSave` 只含 `int` 和 `char[]`，是平凡可复制类型，`memcpy` 合法。
- `&version[0]` 获取 `std::array` 底层连续存储的首地址；`std::array` 保证元素连续。
- 之后用 `picosha2::hash256` 对字节序列做哈希，作为版本/数据一致性校验。

### 15.5 类型双关：`union`

```cpp
union
{
    uint32_t d;
    float f;
} u;
u.d = ...;
return u.f - 3.0f;
```

- C 语言中这是常见的“位模式重解释”技巧；C++ 标准规定读取非活跃成员是 UB。
- 实际编译器（MSVC/GCC/Clang）大多支持，且游戏/图形代码中很常见。
- 现代替代：
  - C++20 `std::bit_cast<float>(u.d)`；
  - 或 `std::memcpy(&f, &d, sizeof(f))`（编译器会优化）。

### 15.6 `reinterpret_cast` 的边界

`src/Application.cpp:182`：

```cpp
const char* byteData = reinterpret_cast<const char*>(indexData1.data());
```

- `reinterpret_cast` 只改变编译期的类型解释，不改变地址。
- 通过 `char*` 访问对象字节是标准允许的；通过 `int*` 访问 `float` 对象的字节则违反严格别名。
- 如果要把字节写文件，最好用 `std::byte`（C++17）或 `unsigned char`，语义更清晰。

### 15.7 大数组与内存布局

`src/Event.h:153`：

```cpp
private:
    int x50[0x10000];
```

这是 65536 个 `int`，约 256 KB，直接作为 `Event` 单例的成员。单例是静态存储期，所以这块内存在程序整个生命周期都存在。

`src/Types.h:496-497`：

```cpp
MAP_INT layer_data_[SUBMAP_LAYER_COUNT][SUBMAP_COORD_COUNT * SUBMAP_COORD_COUNT];
SubMapEvent events_[SUBMAP_EVENT_COUNT];
```

`SubMapInfo` 内嵌了 6 层 × 64×64 的 `int16_t` 地图数据和 200 个事件，对象很大。工程通常按指针/引用传递 `SubMapInfo`，避免拷贝：

```cpp
SubMapInfo* getSubMapInfo(int i);
```

这也是为什么 `Save` 里同时保存 `std::vector<SubMapInfo>`（内存）和 `std::vector<SubMapInfo*>`（指针索引）：避免大对象被反复拷贝。

---

## 16. 工程中未使用的现代特性

为了避免“看到模板就以为用了所有现代特性”，这里明确列出工程 **没有使用** 的东西，以及仅出现在注释/TODO 中的东西。

| 特性 | 状态 | 说明 |
|---|---|---|
| `std::optional` | 仅注释/TODO | `mod/BattleConfig.h` 中写着“以后就不上 std::optional 了”，`getEPP` 仍是返回裸指针 |
| `std::variant` | 未使用 | 多态用虚函数和 `std::function` 替代 |
| `std::any` | 未使用 | 没有通用类型擦除需求 |
| `if constexpr` | 未使用 | 条件分派靠 `enable_if` 和普通 `if` |
| Concepts / `requires` | 未使用 | 模板约束靠 SFINAE |
| Ranges / views | 未使用 | 用迭代器 + `std::transform` / `std::sort` |
| 协程 | 未使用 | 异步用 asio 回调链 |
| Modules | 未使用 | 传统 `#include` + `#pragma once` |
| 结构化绑定 `auto [a,b]` | 未使用 | 访问 `tuple` 用 `std::get` 或直接构造 |
| `std::string_view` | 未使用 | 字符串参数多为 `const std::string&` 或 `const char*` |
| `std::filesystem` | 未使用 | 自己封装 `filefunc` |
| `std::atomic` | 未使用 | 网络线程与主线程通过 asio 回调和状态标志交互，未见显式原子变量 |
| `std::mutex` | 未使用 | `src/Engine.h:407` 为 MinGW 自定义了基于 `SDL_mutex` 的 RAII 包装类 `mutex`，当前未见调用 |
| `std::condition_variable` | 未使用 | 线程同步靠 `io_context_.stop()` + `join()` |
| `std::async` / `std::future` | 未使用 | 只用 `std::thread` |
| CRTP | 未使用 | 没有 `static_cast<Derived*>(this)` 的静态多态 |
| 自定义 deleter | 未使用 | SDL 资源由 `TextureManager` 手动管理 |
| `std::bit_cast` | 未使用 | 用 `union` 做类型双关 |
| `[[nodiscard]]` / `[[maybe_unused]]` | 未使用 | 没有属性标注 |
| `consteval` / `constinit` | 未使用 | 只有 `constexpr` |
| 用户定义字面量 | 未使用 | 没有 `operator""_x` |
| 运算符重载 | 少量使用 | `Point_` 的 `+ - * +=`，`EffectIntsPair::operator+=` |
| 异常处理 | 少量使用 | `try/catch (...)` 包裹 YAML 加载；大部分错误用返回值/错误码 |

工程实际使用的“现代”特性主要是：

- **C++11**：`auto`、范围 for、lambda、`nullptr`、`enum class`、`static_assert`、`std::function`、`std::shared_ptr` / `std::unique_ptr`、右值引用/移动语义、别名模板、默认成员初始化器、`override` / `final` / `= delete` / `= default`。
- **C++14**：`std::make_unique`、`std::index_sequence` / `std::make_index_sequence`、泛型 lambda（个别地方可用但未使用）、返回类型推导（`auto runner_impl`）。
- **C++17**：`std::invoke`、`std::array` 的更广泛使用、类模板实参推导（未显式使用）、`std::error_code` 配合 asio。
- **C++20**：`auto` 参数（简写函数模板），仅 `rModifier` 一处。

---

## 17. 代码中的潜在坑与改进建议

这一节不是“挑错”，而是把前文提到的底层技巧集中起来，说明它们的适用边界。阅读老代码时，知道“哪里不能照抄”比知道“哪里写得巧”更重要。

### 17.1 `MapSquare` 缺少 Rule of Three

`src/Types.h:9-63` 的 `MapSquare<T>` 管理 `T* data_`，但没有：

```cpp
MapSquare(const MapSquare&) = delete;
MapSquare& operator=(const MapSquare&) = delete;
```

默认拷贝是浅拷贝，两个对象共享同一块 `data_`，析构时 double free。工程通过“只用指针持有 `MapSquare`”规避，但这是约定，不是类型系统保证。

改进：

- 禁用拷贝，只允许移动；或
- 改用 `std::vector<T>` 成员。

### 17.2 `return std::move(local)` 阻止 NRVO

`src/BattleNetwork.cpp:284, 295`：

```cpp
return std::move(host);
return std::move(client);
```

改为 `return host;` / `return client;`。C++17 对纯右值保证复制省略，对具名返回值允许 NRVO；显式 `std::move` 只会让编译器退化为移动构造。

### 17.3 `EffectCounter` 移动构造自初始化

`mod/BattleConfig.h:235-237`：

```cpp
counter_(counter_)
```

应为 `counter_(std::move(o.counter_))`。这是移动构造中漏写 `o.` 的典型错误，编译器不会警告（因为 `counter_` 是合法名字），运行时是未定义行为。

### 17.4 `std::vector<std::string>` 引用失效

`mod/BattleMod.cpp` 用 `std::reference_wrapper<std::string>` 指向 `strPool_` 中的元素：

```cpp
strPool_.reserve(baseNode["字符串个数"].as<int>());
strPool_.push_back("");
// ...
std::reference_wrapper<std::string> descRef(strPool_.front());
if (!desc.empty()) {
    strPool_.push_back(desc);
    descRef = strPool_.back();
}
```

`reserve` 只能延缓扩容，不能杜绝。一旦 `push_back` 超过容量，之前所有引用/指针失效，`SpecialEffect::description` 变成悬空引用。

改进：

- 用 `std::deque<std::string>`（push_back 不使已有元素引用失效）；
- 或两遍处理：先收集字符串到 `std::vector`，`reserve` 足够后一次性构建；
- 或按值存储 `std::string`。

### 17.5 tuple 排序的笔误

`src/BattleScene.cpp:632-636`：

```cpp
return std::make_tuple(r1->Progress, r1->ID, r1->X(), r2->Y()) >
       std::make_tuple(r2->Progress, r2->ID, r2->X(), r2->Y());
```

两个 tuple 的第四个元素都是 `r2->Y()`，`Y` 无法参与比较。应改为 `r1->Y()` / `r2->Y()`。

### 17.6 `union` 类型双关

`src/ParticleSystem.cpp:52-62` 读取非活跃 union 成员是 UB。C++20 下改用 `std::bit_cast<float>(u.d)`；C++17 下用 `std::memcpy`。

### 17.7 未对齐/严格别名访问

`src/Event.cpp:95`：

```cpp
kdef_[i][k] = *(int16_t*)(kdef.data() + offset[i] + k * 2);
```

- 如果 `offset[i]` 是奇数，`int16_t*` 可能未对齐；
- 从 `char*` 重新解释为 `int16_t*` 读取，严格别名规则不保证；
- 用 `std::memcpy` 更安全，且通常性能相同。

### 17.8 网络序列化依赖 ABI

`src/BattleNetwork.cpp` 直接 `memcpy` 结构体发送：

- 依赖双方相同的结构体布局、对齐、字节序；
- `RoleSave` 没有 `static_assert(sizeof(...))`，字段变化不会在编译期发现；
- 建议：
  - 为每个传输结构体加 `static_assert`；
  - 显式按字段序列化（小端）；
  - 加协议版本号。

### 17.9 `std::function` 按值传递

```cpp
bool getOpponentAction(..., std::function<void(...)> f);
void handshake(..., std::function<void(std::error_code)> f);
```

按值传参会复制 `std::function`（可能伴随堆分配）。如果回调只在调用期间使用，可以改为 `const std::function<...>&`；如果需要保存，则按值 + `std::move` 更合适（当前 `handshake` 内部 `final_callback_ = f;` 复制了一次）。

### 17.10 `DrawableOnCall` 回调生命周期

```cpp
auto exit = [&waitThis, &ok](std::error_code err) { ... };
waitThis->setEntrance([&net, &serializableRoles, exit]() {
    net->handshake(std::move(serializableRoles), exit);
});
```

- `waitThis`、`ok`、`net`、`serializableRoles` 都是引用捕获，必须活得比 `run()` 久；
- `serializableRoles` 被移动后不能再次使用；
- `exit` 是按值捕获的 `std::function` 副本，内部又引用 `waitThis`/`ok`，形成“回调持有引用”的链，生命周期需要仔细核对。

### 17.11 `std::thread` 与对象生命周期

`BattleNetwork` 的线程捕获 `this`，析构时 `stop()+join()`。如果 `asyncRun()` 之后对象被提前销毁，而 `join()` 之前还有回调访问成员，可能出问题。当前析构顺序是正确的，但任何在析构函数之后仍可能执行的回调都需要审查。

### 17.12 `operator()` 未加 `const`

`src/Scene.cpp:219-224`：

```cpp
bool operator()(PointAStar* point1, PointAStar* point2)
{
    return point1->f > point2->f;
}
```

标准库比较器通常要求可 const 调用。加上 `const` 更规范：

```cpp
bool operator()(PointAStar* point1, PointAStar* point2) const
```

### 17.13 `::tolower` 与负值 `char`

```cpp
std::transform(content.begin(), content.end(), content.begin(), ::tolower);
```

如果 `char` 是有符号的，且字节值 > 127（中文 UTF-8/GBK 很常见），传给 `::tolower` 是负值，行为未定义。安全写法：

```cpp
std::transform(content.begin(), content.end(), content.begin(),
    [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
```

### 17.14 宏的隐式依赖

`GET_OFFSET` 依赖局部变量名 `a`：

```cpp
#define GET_OFFSET(field) (int((char*)(&(a.field)) - (char*)(&a)))
```

宏展开处必须有 `a`。这类宏应改为函数模板/`offsetof`，避免隐式名字依赖。

### 17.15 `BattleNetwork` 假实现缺少虚析构

`#else` 分支的 `BattleNetwork` 没有虚析构，但 `MakeHost` 永远返回 `nullptr`，所以 `unique_ptr<BattleNetwork>` 不会删除派生对象。如果将来假实现返回真实派生对象，就会出问题。建议加上 `virtual ~BattleNetwork() = default;` 保持一致。

### 17.16 单例的拷贝问题

`Event`、`Save` 等单例没有显式删除拷贝构造/赋值。虽然外部无法默认构造，但仍可能通过已有对象复制。建议：

```cpp
Event(const Event&) = delete;
Event& operator=(const Event&) = delete;
```

### 17.17 整数类型混用

工程中大量使用 `int` 表示存档中的 `int16_t` 字段（`src/Event.h:73` 注释也提到“游戏数据中使用的是 int16_t，有降低效率的可能”）。`int` 与 `int16_t` 混用会导致：

- 赋值时截断；
- 比较时符号扩展；
- 结构体布局与存档不一致。

在读写存档/网络协议时，应统一使用固定宽度类型（`int16_t`、`uint32_t`），并显式检查范围。

### 17.18 异常安全

工程中异常使用很少：

- YAML 加载用 `try { ... } catch (...) { ... }`；
- 大部分函数返回 `bool`/`int` 表示失败。

这符合游戏代码“避免异常穿越 C 接口/回调”的风格，但也意味着错误容易被忽略（例如 `sqlite3_exec` 的返回值、`lua_pcall` 的返回值）。关键路径应至少记录日志。

---

## 18. 速查表

### 18.1 语法 → 代码位置 → 关键点

| 语法 | 代码位置 | 关键点 |
|---|---|---|
| 类模板 | `src/Point.h:13`、`src/Types.h:9` | `Point_<T>`、`MapSquare<T>` |
| 别名模板 | `src/Point.h:104`、`src/Types.h:63` | `using Point = Point_<int>;` |
| 函数模板 | `src/GameUtil.h:48` | `template <typename T, typename T2>` |
| 可变参数模板 | `src/GameUtil.h:92`、`src/FunctionTrait.h:5` | `Args&&...`、`sizeof...(Args)` |
| 成员函数指针偏特化 | `src/FunctionTrait.h:10-25` | `F (C::*)(Args...)` |
| `std::is_same` | `src/FunctionTrait.h:24` | 编译期比较返回类型 |
| `std::enable_if` | `src/Event.h:183,193`、`src/Script.h:37,45` | SFINAE 选择重载 |
| `std::index_sequence` | `src/Event.h:184,213` | 展开参数包 |
| `std::make_index_sequence` | `src/Event.h:213`、`src/Script.h:40` | 生成 0..N-1 |
| `(c->*f)(...)` | `src/Event.h:189,199` | 成员函数指针调用 |
| `decltype` | `src/Script.cpp:116` | 取成员函数指针类型 |
| `constexpr` 局部变量 | `src/Script.cpp:116` | 编译期参数个数 |
| C++20 `auto` 参数 | `src/Script.cpp:11` | 简写函数模板 |
| `std::invoke` | `src/Script.cpp:20` | 统一调用成员函数指针 |
| `std::enable_shared_from_this` | `src/RunNode.h:12` | `shared_from_this()` |
| `std::shared_ptr` | `src/RunNode.h:16,25` | 场景树所有权 |
| `std::make_shared` | `src/Application.cpp:100` | 创建节点 |
| `std::dynamic_pointer_cast` | `src/RunNode.h:220` | 安全向下转型 |
| `std::unique_ptr` | `src/BattleNetwork.h:141` | 工厂返回多态对象 |
| `std::make_unique` | `src/BattleNetwork.cpp:278` | C++14 创建独占对象 |
| 右值引用参数 | `src/BattleNetwork.h:72-73` | `vector&&`、`array&&` |
| 移动构造 | `mod/BattleConfig.h:129` | `noexcept` + `std::move` |
| `= delete` | `mod/BattleConfig.h:128,158,177` | 禁止拷贝 |
| `= default` | `mod/BattleConfig.h:98,167` | 默认析构 |
| `std::move` | `mod/BattleMod.cpp:388` 等 | 转移所有权 |
| `noexcept` | `mod/BattleConfig.h:129` | vector 扩容优先移动 |
| `std::function` | `src/DrawableOnCall.h:11` | 类型擦除回调 |
| 捕获 `this` 的 lambda | `src/BattleNetwork.cpp:74` | 异步回调 |
| 递归 lambda | `src/SuperMenuText.cpp:48`（注释） | 需要 `std::function` 或泛型自传参 |
| `std::tuple` 比较 | `src/BattleScene.cpp:627` | 字典序多关键字排序 |
| `std::array` | `src/BattleNetwork.h:108` | 编译期固定大小 |
| `std::transform` | `src/Application.cpp:179` | 批量转换 |
| `std::accumulate` | `mod/BattleMod.cpp:1079` | 自定义折叠 |
| `std::reference_wrapper` | `mod/BattleMod.cpp:49` | 可重新绑定的引用 |
| `std::cref` | `mod/BattleMod.cpp:830` | const 引用包装 |
| `std::pair<int&, int>` | `src/BattleScene.cpp:1291` | 绑定真实成员变量 |
| `std::priority_queue` | `src/Scene.cpp:230` | A* 最小堆 |
| 嵌套函数对象 | `src/Scene.cpp:219` | 自定义比较器 |
| `std::map` 节点稳定性 | `src/Scene.cpp:226` | 保存元素指针 |
| `std::unordered_map` | `src/Font.h:23`、`mod/BattleConfig.h:296` | 哈希查找 |
| `std::chrono` | `src/Engine.h:180` | 延时/计时 |
| `std::thread` | `src/BattleNetwork.h:42` | asio 事件循环线程 |
| `std::random_device` | `src/BattleNetwork.cpp:164` | 随机种子 |
| `std::error_code` | `src/BattleNetwork.h:68` | 非异常错误传递 |
| `std::memcpy` | `src/BattleNetwork.cpp:310` | 平凡可复制对象序列化 |
| `static_assert` | `src/BattleNetwork.h:62` | 布局/大小校验 |
| `union` 类型双关 | `src/ParticleSystem.cpp:52` | 位模式转 float |
| `reinterpret_cast` | `src/Application.cpp:182` | 字节视图 |
| `enum class` | `src/Types.h:99` | 强类型枚举 |
| 旧式 `enum` | `src/Types.h:73` | 编译期常量 |
| 纯虚函数 | `src/BattleNetwork.h:78` | 接口 |
| `override` | `src/BattleNetwork.h:118` | 显式重写 |
| 虚析构 | `src/BattleNetwork.h:31` | 多态销毁 |
| `dynamic_cast` | `src/Event.cpp:131` | 运行时向下转型 |
| `friend class` | `src/TextureManager.h:45` | 受控访问 |
| Meyers Singleton | `src/Event.h:19`、`src/Save.h:47` | 函数内静态对象 |
| 条件编译 | `src/BattleNetwork.h:3,147` | 有/无网络两套实现 |
| 字符串化 `#` | `src/Event.cpp:152`、`src/Script.cpp:110` | 宏参数转字符串 |
| token 粘贴 `##` | `src/RunNode.h:8` | 拼接标识符 |
| 编译期手写反射 | `src/NewSave.cpp:8`、`src/Script.cpp:11` | 字段偏移表 + `std::invoke` |

### 18.2 推荐阅读顺序

如果你想按“从易到难”学习这个工程里的高级语法，建议：

1. **模板基础**：`src/Point.h` → `src/Types.h`（`Point_<T>`、`MapSquare<T>`）。
2. **函数模板与可变参数**：`src/GameUtil.h`（`limit`、`LOG`）。
3. **模板元编程**：`src/FunctionTrait.h`（先只看 25 行）→ `src/Event.h:182-214`（enable_if + index_sequence）。
4. **宏与模板组合**：`src/Script.cpp:110-127`（Lua 注册宏）→ `src/Event.cpp:147-160`（switch 生成宏）。
5. **C++20 与反射雏形**：`src/Script.cpp:11-46`（auto 参数 + std::invoke + 字段偏移）。
6. **智能指针与树**：`src/RunNode.h` → `src/RunNode.cpp:481-518`（enable_shared_from_this）。
7. **移动语义**：`mod/BattleConfig.h` 全文 → `mod/BattleConfig.cpp` 的构造函数 → `mod/BattleMod.cpp` 的工厂函数。
8. **Lambda 与回调**：`src/DrawableOnCall.*` → `src/BattleNetwork.cpp:70-95, 301-360` → `src/SuperMenuText.cpp:24-56`。
9. **STL 进阶**：`src/Scene.cpp:203-260`（A* + priority_queue + map）→ `src/BattleScene.cpp:623-639, 1291-1297`（tuple、pair<int&,int>）→ `mod/BattleMod.cpp:44-55, 1074-1082`（reference_wrapper、accumulate）。
10. **底层技巧**：`src/NewSave.cpp:8-10` → `src/ParticleSystem.cpp:48-62` → `src/Application.cpp:177-190`。

### 18.3 一句话总结

这个工程的高级语法不是“为了炫技”，而是围绕三个真实问题展开的：

- **如何用一套代码描述几十条事件指令？** → 成员函数指针 trait + `enable_if` + `index_sequence` + 宏。
- **如何让配置驱动的战斗特效既灵活又不互相拷贝？** → 多态 + `unique_ptr` + move-only 类型 + `std::function`。
- **如何管理大量 UI/场景对象的生命周期？** → `shared_ptr` + `enable_shared_from_this` + 组合模式 + 虚函数钩子。

理解了这三条主线，再回头看零散的语法点，就不会觉得它们是无源之水。
