# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

围棋练习助手 (Go Practice Assistant) — a C++14 / Qt 5 desktop application for the board game Go. It supports SGF game record viewing/editing, joseki (定式) practice, AI analysis via KataGo, and board image recognition via OpenCV.

## Build

Requires: Qt 5 (modules: core, gui, widgets, charts), MinGW, OpenCV 4.10.0 (expected at `../cvbuild/install/` relative to project root).

```bash
qmake weiqi.pro
make            # or mingw32-make on Windows
```

Or open `weiqi.pro` in Qt Creator and build from there.

No test suite exists.

## Architecture

All source files are in the project root (flat layout). Auto-generated `ui_*.h` files come from Qt's `uic`.

### Core Components

- **`boardwidget.h`** (~360 lines) — `GoBoardWidget` class declaration with nested types `Filed` and `Region`. Methods are implemented across 5 .cpp files:
  - **`boardwidget.cpp`** — Constructor, mode switching, move/capture logic, utility functions.
  - **`boardwidget_paint.cpp`** — `paintEvent`, mouse/keyboard events, board rendering, AI analysis display.
  - **`boardwidget_territory.cpp`** — Territory calculation, flood-fill, eye detection, game-end scoring, region ownership.
  - **`boardwidget_dingshi.cpp`** — Joseki matching, selection display, book management, rotation/symmetry transforms.
  - **`boardwidget_sgf.cpp`** — SGF file read/write, tree node management, TreeWidget display, compression.

- **`piece.h/.cpp`** — Core data types: `Piece`, `JudgeInfo`, `AnalyzeInfo`, `InfoMove`; enums `PieceColor`, `BoardModeType`, `GameState`, `PutPieceType`.

- **`sgfparser.h/.cpp`** — SGF file parser/writer. `SGFTreeNode` is a branching tree (each node has a `branches` vector and `weak_ptr` parent). `SGFParser` reads/writes `.sgf` files.

- **`gamesettings.h/.cpp`** — Player names, komi, board size, scoring rules (Chinese/Korean/Japanese), time control, scores.

### AI Integration

- **`kata.h/.cpp`** — `Kata` class launches KataGo as a child process via `QProcess`, communicates over GTP protocol (stdin/stdout). Runs on a dedicated `QThread`. Supports: `genmove`, `kata-analyze`, `calculateScore`, full-game analysis ("eagle eye"). `AnalysisReport` generates move quality reports with win-rate charts. A `ThreadSafeQueue` buffers output between threads.

- KataGo executable/model/config paths are currently hardcoded in `kata.cpp` (around line 89–93).

### Image Recognition

- **`imagerecognition.h/.cpp`** — Uses OpenCV to recognize Go board positions from screenshots (pasted from clipboard). Multiple recognition algorithms using contour detection, HoughCircles, HSV color segmentation, and binary thresholding. Converts `QImage` ↔ `cv::Mat`.

### Joseki (定式) System

- **`dingshishow.h/.cpp`**, **`dingshishowwidget.h/.cpp`** — Display joseki continuation patterns. Joseki data stored as SGF trees, with board-position matching that supports rotation and color swap.

### Key Communication Patterns

- `MainWindow` orchestrates all components via Qt signals/slots.
- KataGo runs in a background `QThread`; all UI updates go through queued signal connections.
- `SGFTreeNode` uses `shared_ptr`/`weak_ptr` for tree navigation with parent back-references.

## Conventions

- Qt signal/slot connections throughout; custom metatypes registered in `main.cpp`.
- C++14 features (smart pointers, lambdas, auto).
- UI defined in `.ui` files (Qt Designer) with generated `ui_*.h` headers.
- GTP protocol logs are written to `gtp_logs/` directory.
