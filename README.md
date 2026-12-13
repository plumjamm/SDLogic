# SDLogic

> 本人是一个计算机初学者，这只是一个练手的小项目，可能不怎么完美，希望大家见谅^^

> 用 HTML/CSS 描述界面，交给 SDL3 绘制的声明式 UI 渲染引擎。

**SDLogic** 是一个 C++20 库：提供一份 **HTML 结构描述 + CSS 样式**，它会解析、布局，然后用 **SDL3** 在窗口里绘制出完整、可交互的界面——无需手写任何 SDL 绘制代码。

数据沿单向流水线变换：

```
解析 (Parsing) → 样式计算 (Style Resolution) → 布局 (Layout) → 绘制 (Rendering)
```

## 特性

- ✨ **声明式**：只用css描述界面长什么样，渲染细节交给引擎
- 🧱 **分层架构**：DOM / CSS / Style / Layout / Render 各层职责清晰，便于扩展与替换后端
- 🔌 **依赖 SDL3**：仅库内部使用，PRIVATE 链接，不向使用方泄漏头文件

## 目录结构

```
sdlogic/
├── include/sdlogic/          # 公共头文件（接口层）
│   ├── api/                   #   基础类型 Point/Size/Rect/Insets/Color + 版本
│   └── dom/                   #   元素树 Element（M2）
├── src/                       # 实现层，与 include 一一对应
│   ├── api/version.cpp        # 版本实现
│   └── dom/Element.cpp        # 元素树实现
├── examples/demo.cpp          # 集成示例
├── tests/test_main.cpp        # 单元测试（M1 Rect + M2 Element）
└── SDL_lib/                   # SDL3-devel-3.4.2-mingw（已入库）
```

## 构建

依赖：CMake ≥ 3.25、支持 C++20 的编译器（如 MinGW-w64 / GCC）、SDL3 开发库。

```bash
cmake -S . -B build -G "MinGW Makefiles"   # 或 Ninja / 你喜欢的生成器
cmake --build build
```

生成产物：

- `sdlogic.dll` —— 共享库
- `sdlogic_test.exe` —— 单元测试
- `sdlogic_demo.exe` —— 示例程序



## 许可

暂时没有QwQ