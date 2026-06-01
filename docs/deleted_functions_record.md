# boardwidget.h 已删除函数记录

删除日期: 2026-06-01
删除原因: 这些函数在代码中无任何调用，属于开发过程中的尝试性代码。
如需恢复，可通过 `git log` 查找对应提交，使用 `git show <commit> -- boardwidget.h` 查看完整代码。

---

## 1. floodFill2

- **位置**: 原 boardwidget.h 约 L2985-3012
- **函数签名**: `bool floodFill2(int x, int y, std::vector<std::vector<bool>>& visited, int& blackTerritory, int& whiteTerritory, int spaceTerritory, std::set<std::pair<int, int>>& liberties)`
- **设计思路**: 不考虑虎口连接，只考虑直连的flood fill版本。与最终采用的 floodFill4/floodFill5 相比，这个版本不处理虎口（假眼）的连通性判断，简单地按同色棋子直接连通来计算领地。
- **状态**: 未被调用，被 floodFill4 取代。

## 2. floodFill3

- **位置**: 原 boardwidget.h 约 L3015-3055
- **函数签名**: `bool floodFill3(int x, int y, std::vector<std::vector<bool>>& visited, int& blackTerritory, int& whiteTerritory, int spaceTerritory, std::set<std::pair<int, int>>& liberties)`
- **设计思路**: 能整体连片，但不能推理两块棋是否相连。在 floodFill2 基础上增加了 Spacevisited 数组来处理空白点的连通扩展——当遇到空白点时，会检查空白点周围的同色棋子并加入搜索。这是向 floodFill4 过渡的中间版本。
- **状态**: 未被调用，被 floodFill4 取代。

## 3. floodFill6

- **位置**: 原 boardwidget.h 约 L3172-3247
- **函数签名**: `bool floodFill6(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties)`
- **设计思路**: 能整体连片，能推理两块棋是否相连。这是最复杂的flood fill尝试版本，尝试同时处理：
  - 同色棋子连通（直接扩展）
  - 异色棋子处理：通过 `getAceOfPoint` 判断对方棋子的气数，如果气=1（绝对判定）则认为是死子并穿透继续搜索；如果气=2（非绝对判定）则通过 `canbeZhengzi` 判断是否为正子（可能被吃的棋子）。
  - 空白点处理：通过 `floodFill7` 建立 `Filed`（区域）索引，使用 `indexMap` 缓存已计算的区域。
  - 这个版本的思路是通过智能判断死活棋来扩大连通范围，但过于复杂且存在倒扑等特殊情况的判断问题。
- **状态**: 未被调用。最终采用了更简单可靠的 floodFill4 + floodFill5 组合方案。

## 4. countCapturedStones

- **位置**: 原 boardwidget.h 约 L3326-3349
- **函数签名**: `int countCapturedStones(int color)`
- **设计思路**: 统计已提子数目。通过遍历棋盘，对每个敌方棋块调用 floodFill 判断是否被完全围住，如果被围住则将其计入被提子数。
- **状态**: 未被调用，被 countCapturedStones2 取代。countCapturedStones2 使用更直接的方式计算被提子数（通过对比棋盘状态变化）。

---

## 保留的 flood fill 系列函数（仍在使用）

| 函数名 | 用途 |
|--------|------|
| `floodFill` (2参数) | 基础flood fill，计算空白连通区域和边界黑白棋数量 |
| `floodFill` (6参数) | 扩展flood fill，计算领地时使用 |
| `floodFill4` | 能连片、能推理两块棋是否相连的版本（通过虎口判断） |
| `floodFill5` | floodFill4 的变体，处理异色棋子的连通 |
| `floodFill7` | 对单个空白点进行连片，建立 Filed 区域索引 |
| `countCapturedStones2` | 计算被提取的棋子数量（实际使用的版本） |
