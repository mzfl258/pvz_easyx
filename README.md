# 祥目pvz_easyx# 祥目 pvz_easyx

基于 C++14 与 EasyX 的 2D 对战演示项目（Plants-like 风格）。本仓库实现了基本的场景管理、动画图集、玩家与子弹系统、平台与碰撞、摄像机与 UI 状态栏，并集成了音效播放与批处理绘制以提升渲染体验。

## 项目简介

- 项目名：祥目 pvz_easyx  
- 类型：2D 平台对战演示（单机本地对战）  
- 主要功能：菜单、角色选择、实战场景、玩家控制、子弹与碰撞、状态栏与胜利判定、音效与动画播放

## 主要实现（基于源码）
- 场景系统：实现了 `MenuScene`、`SelectorScene`、`GameScene`，由 `SceneManager` 负责场景切换与分发输入/更新/绘制调用（参见 `scene_manager.h`、`game_scene.h`）。  
- 资源加载：在 `main.cpp` 的 `load_game_resources()` 中加载图片、图集（`Atlas`）、字体与音频，并使用 `mciSendString` 打开音频别名。  
- 动画与图集：使用 `Atlas` 管理分帧贴图，动画通过各角色的 `Animation`（图集中帧间隔、循环控制）进行播放（参见各角色头文件，如 `peashooter_player.h`）。  
- 玩家与子弹：实现 `Player` 派生类（示例：`PeashooterPlayer`），子弹类型通过 `Bullet` 派生实现并由 `bullet_list` 管理，发射、碰撞与回调在玩家与子弹逻辑中实现。  
- 平台与碰撞：`Platform` 用于场景内平台摆放并定义碰撞范围，`GameScene` 在进入时创建并初始化平台列表（参见 `game_scene.h`）。  
- UI 状态栏：`StatusBar` 显示头像、HP/MP 条（参见 `status_bar.h`），在比赛中同步显示玩家状态。  
- 摄像机与渲染：采用 `Camera` 进行视口管理，主循环使用 `BeginBatchDraw`/`FlushBatchDraw` 批处理绘制以减少闪烁；主循环目标帧率在源码中以 `FPS = 60` 控制（参见 `main.cpp`）。  
- 音效：通过 `mciSendString` 打开与播放音频别名（背景音乐、射击、爆炸、UI 音效等），相关别名在 `load_game_resources()` 中注册。

## 技术栈
- 语言与标准：C++14（STL、lambda）  
- 渲染与窗口：EasyX（EasyX 图形库）  
- 平台：Windows（使用 Win32 多媒体接口 `mciSendString` 播放音频）  
- 开发工具：Visual Studio（工程以 Visual Studio 为主）

## 构建与运行

1. 克隆仓库：  
   `git clone https://github.com/mzfl258/pvz_easyx.git`  

2. 环境要求：  
   - Windows（推荐 Windows 10/11）  
   - Visual Studio（含 C++ 桌面开发）  
   - EasyX 库（按 EasyX 安装/配置说明将头文件与库链接到项目，或将 EasyX 放到工程可访问位置）  

3. 运行步骤：  
   - 在 Visual Studio 中打开本项目（或加载现有解决方案/工程），确认项目的包含路径与库路径包含 EasyX。  
   - 构建项目并运行。运行时需确保项目的 `resources` 目录位于可执行文件可访问的位置（图片、图集、音频、字体等资源由 `main.cpp` 的 `load_game_resources()` 加载）。

## 资源说明

- 所有运行时资源位于 `resources/` 目录下（图片、分帧图集、音频、字体等）。  
- `main.cpp` 中会加载以下资源类型：场景背景、角色选择图、角色头像、平台贴图、角色图集（通过路径模板加载分帧图片）、子弹与效果图集、以及音频文件（通过 `mciSendString` 注册别名）。  
- 若资源文件缺失，游戏可能无法正确显示或播放音效，请确保 `resources/` 文件夹完整。

## 控制与配置

- 输入与按键处理在代码层实现（输入分发在 `SceneManager`/`Scene` 与 `Player` 的 `on_input` 中）。键位说明在资源图片 `resources/1P_desc.png` 和 `resources/2P_desc.png` 中以图形方式展示。  
- 在 `GameScene` 中按键事件也用于切换调试显示（源码中 `Q` 键用于切换 `is_debug` 标志，参见 `game_scene.h`）。
