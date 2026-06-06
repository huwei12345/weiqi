# 围棋练习助手 - 项目文档

## 一、项目概况

围棋练习助手（Weiqi Practice Assistant）是一个 C++14 / Qt 5 桌面应用，用于围棋学习和分析。主要功能包括 SGF 棋谱管理、定式练习、KataGo AI 分析、棋盘图像识别等。

- **语言**：C++14
- **框架**：Qt 5.14.2（模块：core, gui, widgets, charts）
- **构建系统**：qmake
- **编译器**：MinGW 7.3.0 64-bit
- **代码规模**：约 13,500 行，所有源文件平铺在根目录（无子目录）

---

## 二、外部依赖

| 依赖 | 版本 | 用途 | 路径 |
|------|------|------|------|
| Qt | 5.14.2 | GUI 框架 | `F:/qt5.14/5.14.2/mingw73_64/` |
| MinGW | 7.3.0 64-bit | 编译器 | `F:/qt5.14/Tools/mingw730_64/` |
| OpenCV | 4.10.0 | 棋盘图像识别 | `G:/cvbuild/install/`（相对路径 `../cvbuild/install/`） |
| KataGo | v1.15.3 | AI 引擎（GTP 协议） | 硬编码在 `kata.cpp`，运行时通过 QProcess 调用 |

### 运行时 DLL 需求

程序启动需要以下 DLL（需与 exe 同目录或在 PATH 中）：

**Qt 核心**：
- `Qt5Core.dll`
- `Qt5Gui.dll`
- `Qt5Widgets.dll`
- `Qt5Charts.dll`

**MinGW 运行时**：
- `libgcc_s_seh-1.dll`
- `libstdc++-6.dll`
- `libwinpthread-1.dll`

**OpenCV**：
- `libopencv_world4100.dll`（项目根目录已包含）

**Qt 平台插件**（必须在 `platforms/` 子目录下）：
- `platforms/qwindows.dll`

---

## 三、编译部署流程

### 命令行编译

```bash
# 1. 用 Qt 5.14.2 的 qmake 生成 Makefile
F:/qt5.14/5.14.2/mingw73_64/bin/qmake.exe weiqi.pro -spec win32-g++ "CONFIG+=debug" "CONFIG+=qml_debug"

# 2. 编译
mingw32-make -j$(nproc)

# 3. 产物位于 debug/weiqi.exe
```

### Qt Creator 编译

直接用 Qt Creator 打开 `weiqi.pro`，选择 Kit "Desktop Qt 5.14.2 MinGW 64-bit"，点击构建即可。

### 部署运行

编译后需要将 DLL 复制到 exe 同目录：

```bash
# Qt DLL
cp F:/qt5.14/5.14.2/mingw73_64/bin/Qt5{Core,Gui,Widgets,Charts}.dll debug/

# MinGW 运行时
cp F:/qt5.14/Tools/mingw730_64/bin/lib{gcc_s_seh-1,stdc++-6,winpthread-1}.dll debug/

# OpenCV
cp libopencv_world4100.dll debug/

# Qt 平台插件
mkdir -p debug/platforms
cp F:/qt5.14/5.14.2/mingw73_64/plugins/platforms/qwindows.dll debug/platforms/
```

或者使用 Qt 的 `windeployqt` 工具自动收集依赖：

```bash
F:/qt5.14/5.14.2/mingw73_64/bin/windeployqt.exe debug/weiqi.exe
```

### KataGo 配置

KataGo 路径目前硬编码在 `kata.cpp` 第 89-93 行，需要手动修改：

```cpp
QString kataGoPath = "D:\\download\\katago-v1.15.3-eigen-windows-x64\\katago.exe";
QString modelFilePath = "D:\\download\\katago-v1.15.3-eigen-windows-x64\\kata1-b15c192-s1672170752-d466197061.txt.gz";
QString configFilePath = "D:\\download\\katago-v1.15.3-eigen-windows-x64\\default_gtp.cfg";
```

---

## 四、架构设计

### 整体架构

```
MainWindow (主窗口，UI 调度中心)
    │
    ├── GoBoardWidget (boardwidget.h, 核心棋盘组件)
    │       ├── GoGameLogic  — 棋盘状态、落子、吃子、气的计算、目数计算
    │       └── GoBoardWidget — 渲染 paintEvent、鼠标交互、模式管理
    │
    ├── Kata (kata.h/.cpp, AI 引擎)
    │       └── 运行在独立 QThread，通过 GTP 协议与 KataGo 子进程通信
    │
    ├── ImageRecognition (imagerecognition.h/.cpp)
    │       └── OpenCV 图像识别，从截图识别棋盘
    │
    ├── SGFParser (sgfparser.h/.cpp)
    │       └── SGF 棋谱解析/写入，SGFTreeNode 支持分支树
    │
    ├── DingShiShow (dingshishow*.h/.cpp)
    │       └── 定式展示组件
    │
    └── 各种 Dialog (about, help, setting, deepanalyze, judgecalc...)
```

### 核心组件说明

**`boardwidget.h`**（~5600 行）— 项目最大的文件，包含：
- `GoGameLogic`：棋盘状态 (`vector<vector<Piece>>`)、落子验证、吃子逻辑（气的计算）、目数计算（flood-fill）、SGF 树管理
- `GoBoardWidget`：继承 GoGameLogic，负责所有渲染 (`paintEvent`) 和用户交互
- `Filed` 内部类：目数计算用的区域表示
- 眼位判断系列函数（12 个，按空数 × 位置分类）
- 支持的模式：`PlayMode`、`TryMode`、`PutMode`、`PracticeMode`、`SearchMode`、`DingShiMode`、`AIMode`、`ChooseMode`

**`kata.h/.cpp`** — KataGo 集成：
- `Kata` 类在独立 QThread 运行
- 通过 `QProcess` 启动 KataGo 子进程，GTP 协议通信
- 支持：`genmove`（AI 落子）、`kata-analyze`（实时分析）、`calculateScore`（形势判断）、`calculateEndScore`（智能裁判）、`analyzeFullGame`（鹰眼分析）
- `ThreadSafeQueue` 缓冲分析输出
- `AnalysisReport` 生成分析报告（妙手/恶手/吻合度统计）

**`sgfparser.h/.cpp`** — SGF 棋谱处理：
- `SGFTreeNode`：分支树节点，`shared_ptr`/`weak_ptr` 管理父子关系，`branches` 向量存储分支
- `SGFParser`：解析和保存 `.sgf` 文件
- `boardHistory` 字段存储每步的棋盘快照

**`piece.h/.cpp`** — 核心数据类型：
- `Piece`：棋子（颜色、行列、手数）
- `JudgeInfo`：AI 形势判断数据（所有权、胜率、目数差）
- `AnalyzeInfo` / `InfoMove`：分析结果（推荐着法、胜率、访问量）
- 枚举：`PieceColor`、`BoardModeType`、`GameState`、`PutPieceType`

**`imagerecognition.h/.cpp`** — 图像识别：
- 从剪贴板读取截图，OpenCV 识别棋盘局面
- 多种算法：轮廓检测 + HoughCircles、HSV 颜色分割、二值化阈值

**`dingshishow*.h/.cpp`** — 定式系统：
- 定式以 SGF 树存储
- 支持棋盘局面匹配（含旋转和颜色互换）
- `ChooseStepDialog` 框选棋盘区域搜索定式

### 数据流向

- `MainWindow` 作为调度中心，通过 Qt 信号槽连接各组件
- `GoBoardWidget` 持有棋盘状态和 SGF 树
- `Kata` 在后台线程运行，所有 UI 更新通过信号槽回到主线程
- `ThreadSafeQueue<QString>` 在 Kata 线程和 UI 线程之间缓冲分析数据

---

## 五、功能列表

### 1. 棋谱管理
- 读取/保存 SGF 文件，支持分支树结构
- 落子树 UI（`pieceTree`），点击跳转对应手数
- 滑块进度条、前进/后退一手/五手、跳转到指定手数
- 右键菜单删除节点、悔棋（连退两步）

### 2. 棋盘模式
- **PlayMode**：正常对弈
- **TryMode**：试下模式，落子不提交
- **PutMode**：自由摆放（摆黑/摆白）
- **AIMode**：与 KataGo AI 对弈
- **PracticeMode**：练习模式
- **SearchMode**：搜索模式
- **DingShiMode**：定式模式
- **ChooseMode**：框选定式选点

### 3. AI 分析（KataGo 集成）
- 实时分析：`kata-analyze` 持续输出推荐着法和胜率
- 形势判断：`kata-raw-nn` 获取神经网络评估
- 智能裁判：`final_score` 判定终局结果
- 鹰眼分析（开发中）：`analyzeFullGame` 逐手分析整盘棋
  - 统计 AI 一选吻合度、三选吻合度
  - 标记妙手（胜率涨 10%+）、恶手（胜率跌 20%+）、不佳（跌 10-20%）
  - 胜率折线图 + 目数差折线图（Qt Charts）

### 4. 定式系统
- 定式以 SGF 树存储，可加载定式库文件
- 棋盘局面匹配（支持旋转和颜色互换）
- 匹配成功后显示后续着法
- 框选棋盘区域搜索定式
- 当前着法顺序可入库保存

### 5. 图像识别
- 从剪贴板读取截图，OpenCV 识别棋盘局面
- 多种识别算法（轮廓检测、颜色分割、二值化）

### 6. 其他
- 自动播放（定时器前进一手）
- 手数显示（最近 5 手高亮）
- AI 推荐选点高亮显示
- 胜率条实时显示黑白胜率
- 贴目/让子设置
- 时间控制（基础框架）

---

## 六、已知问题

### 架构问题

1. **`boardwidget.h` 严重臃肿（5607 行，占 41% 代码量）**
   - 所有实现都写在头文件中，`boardwidget.cpp` 只有 4 行
   - 包含：GoGameLogic、GoBoardWidget、Filed 内部类、眼位判断、目数计算、定式匹配、所有 paintEvent 代码
   - 影响：任何修改都要全量重编、增量编译失效、可读性差

2. **SGFParser 实现在头文件中**
   - `sgfparser.cpp` 只有 3 行，所有逻辑在 `sgfparser.h`

3. **头文件互相包含**
   - `sgfparser.cpp` include 了 `boardwidget.h`，`boardwidget.h` include 了 `sgfparser.h`

### 代码质量问题

4. **大量重复代码**
   - 手数显示逻辑复制了 3 次：`updateMoveLabel`、`updateVirtualMoveLabel`、`updateTrySeq`
   - 眼位判断有 12 个函数（按空数 × 位置排列），逻辑高度相似
   - 绘制棋子的代码在 `paintEvent` 中重复多次

5. **KataGo 路径硬编码**
   - `kata.cpp:89-93` 写死路径，虽然有 SettingPage 但未使用

6. **调试输出过多**
   - `SGFTreeNode` 构造/析构、`Filed` 构造/析构都有 `qDebug()`，正常使用产生大量无用输出

7. **魔法数字**
   - 硬编码的 `30`（margin）、`19`（boardSize）、`128`（透明度）、`5`（显示手数数量）等，无命名常量

8. **不安全的内存管理**
   - `kata.cpp:186-198` 中 `new Piece` 的所有权语义不清晰
   - line 198 的 `emit getAIPieceSuccess(nullptr)` 在正常路径后也会执行，导致两次 emit

9. **SGF 分支解析 bug**
   - `sgfparser.h:128-178` 的 `parseBranch` 遇到 `(` 时递归调用传入当前节点 `cur`，分支会被错误附加到当前位置

10. **未使用的变量和参数**
    - 编译产生多个 `-Wunused-variable` 和 `-Wunused-parameter` warning

### 性能问题

11. **`paintEvent` 中每帧重新创建 QFont/QPen/QBrush**
    - `updateMoveLabel`、`paintAIAnalyze` 等函数内部重复创建绘图对象

12. **目数计算的 floodFill 每次分配大量 shared_ptr**
    - `Filed` 对象通过 `shared_ptr` 管理，每次形势判断创建数百个小对象

13. **`analyzeFullGame` 同步阻塞**
    - 逐手发送命令并 `waitForFinished` 轮询等待，对 200 手棋局会阻塞很久

### 功能问题

14. **鹰眼分析图表数据硬编码**
    - `deepanalyzedialog.cpp:20-23` 中柱状图数据是假的（`*set1 << 10` 等），未使用实际 analysis 数据

15. **没有错误处理**
    - KataGo 启动失败、SGF 解析失败、OpenCV 识别失败等场景，要么静默忽略，要么只有 `qDebug`

16. **线程安全问题**
    - 用户同时使用实时分析和鹰眼分析时，会产生 KataGo 进程 stdin/stdout 的竞态

---

## 七、优化项（按优先级）

| 优先级 | 问题 | 建议 |
|--------|------|------|
| P0 | boardwidget.h 5600 行全在头文件 | 拆分实现到 .cpp，按功能分文件 |
| P0 | SGF 分支解析 bug | 修复 parseBranch 的分支处理逻辑 |
| P0 | KataGo 路径硬编码 | 从 SettingPage 读取配置 |
| P1 | 重复代码（手数显示、眼位判断） | 提取公共函数，用模板或参数化 |
| P1 | 鹰眼图表数据硬编码 | 接入实际分析数据 |
| P1 | 线程安全 | 鹰眼分析期间禁止同时启动实时分析 |
| P2 | 魔法数字 | 定义常量 |
| P2 | 调试输出过多 | 条件编译或日志级别控制 |
| P2 | paintEvent 性能 | 缓存 QFont/QPen/QBrush |
| P2 | 内存泄漏风险 | 统一智能指针管理 |
| P2 | 编译 warning | 清理未使用变量和参数 |
| P2 | weiqi.pro.user | 加入 .gitignore，避免提交本地配置 |

---

## 八、项目文件清单

### 核心源文件

| 文件 | 行数 | 说明 |
|------|------|------|
| `boardwidget.h` | 5607 | 棋盘核心（GoGameLogic + GoBoardWidget + Filed） |
| `mainwindow.cpp` | 880 | 主窗口逻辑 |
| `kata.cpp` | 574 | KataGo AI 集成 |
| `sgfparser.h` | 271 | SGF 解析器（实现在头文件中） |
| `piece.h` / `.cpp` | 122 / ~80 | 核心数据类型 |
| `imagerecognition.h` / `.cpp` | 16 / ~200 | OpenCV 图像识别 |
| `gamesettings.h` / `.cpp` | - | 游戏规则设置 |
| `timecontrol.h` / `.cpp` | - | 时间控制 |
| `gameresearch.h` / `.cpp` | - | 研究模式（大部分 stub） |

### UI 文件

| 文件 | 说明 |
|------|------|
| `mainwindow.ui` | 主窗口布局 |
| `aboutdialog.ui` | 关于对话框 |
| `helppage.ui` | 帮助页面 |
| `settingpage.ui` | 设置页面 |
| `deepanalyzedialog.ui` | 深度分析对话框 |
| `judgecalcdialog.ui` | 形势判断对话框 |
| `choosestepdialog.ui` | 定式步数选择对话框 |

### 工具类

| 文件 | 说明 |
|------|------|
| `threadsafequeue.h` | 线程安全队列（QMutex + QQueue） |
| `MyProtocolStream.h` / `.cpp` | 二进制协议序列化（为未来网络对弈预留） |
| `winratebar.h` / `.cpp` | 胜率条组件 |
| `winrategraph.h` / `.cpp` | 胜率图表组件（Qt Charts） |

### 资源文件

| 文件 | 说明 |
|------|------|
| `src.qrc` | Qt 资源文件 |
| `black.png` / `white.png` | 棋子图片 |
| `appIcon.jpg` | 应用图标 |
| `play.sgf` / `ds.sgf` | 示例棋谱 |
| `libopencv_world4100.dll` | OpenCV 运行时库 |
| `gtp_logs/` | KataGo GTP 协议日志目录 |
