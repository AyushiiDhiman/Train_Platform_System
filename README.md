# Train Platform Scheduling System (C++)

A modular C++ system for allocating railway platforms using a **greedy approach** backed by a **min-heap priority queue**. Each responsibility is cleanly separated into its own module with a dedicated header + source file.

---

## 📁 File Structure

```
train_platform_system/
├── main.cpp                    ← Menu-driven driver
├── train.h                     ← Shared Train data structure
│
├── time_utils.h / .cpp         ← Module 3:  Time Utility
├── file_handler.h / .cpp       ← Module 2:  File Handling
├── input_module.h / .cpp       ← Module 1:  Input
├── sorting_module.h / .cpp     ← Module 4:  Sorting
├── priority_queue_module.h/.cpp← Module 5:  Min-Heap Priority Queue
├── platform_manager.h / .cpp   ← Module 6:  Dynamic Platform Mgmt
├── allocation_module.h / .cpp  ← Module 7:  Allocation (Core Logic)
├── output_module.h / .cpp      ← Module 8:  Output
├── query_module.h / .cpp       ← Module 9:  Time-Based Query
├── delay_module.h / .cpp       ← Module 10: Delay Handling
├── reallocation_module.h / .cpp← Module 11: Reallocation
│
├── Makefile
└── README.md
```

---

## 🔨 Build & Run

### Linux / macOS
```bash
make          # Build
make run      # Build and run
make clean    # Remove binaries
```

### Windows (g++ / MinGW)
```bash
g++ -std=c++17 -Wall -O2 -o train_system main.cpp time_utils.cpp file_handler.cpp \
    input_module.cpp sorting_module.cpp priority_queue_module.cpp platform_manager.cpp \
    allocation_module.cpp output_module.cpp query_module.cpp delay_module.cpp \
    reallocation_module.cpp
train_system.exe
```

---

## 🧩 Module Descriptions

| # | Module | File(s) | Responsibility |
|---|--------|---------|----------------|
| 1 | Input | `input_module` | Collect train data interactively, save to `trains.txt` |
| 2 | File Handling | `file_handler` | Read/write `trains.txt` and `allocation.txt` |
| 3 | Time Utility | `time_utils` | HH:MM ↔ minutes conversion, time math, validation |
| 4 | Sorting | `sorting_module` | Stable sort trains by arrival time |
| 5 | Priority Queue | `priority_queue_module` | Min-heap tracking earliest-departing platform |
| 6 | Platform Manager | `platform_manager` | Dynamic platform ID creation and reuse pool |
| 7 | Allocation | `allocation_module` | Greedy scheduling using heap + platform manager |
| 8 | Output | `output_module` | Console display + write to `allocation.txt` |
| 9 | Query | `query_module` | Status report at query time `t` (arrival ≤ t < departure) |
| 10 | Delay | `delay_module` | Apply delay, update departure, detect conflicts |
| 11 | Reallocation | `reallocation_module` | Partial (preferred) or full reallocation on conflict |

---

## 🚀 Typical Workflow

```
1. Run program
2. Choose Option 1 → Enter train data (saved to trains.txt)
3. Choose Option 2 → Run greedy allocation (saved to allocation.txt)
4. Choose Option 3 → Query which platforms are occupied at a time
5. Choose Option 4 → Apply a delay and auto-resolve conflicts
6. Choose Option 5 → View current allocation table
```

---

## 🔬 Algorithm

The core **greedy approach** (Module 7):

1. Sort trains by arrival time (Module 4).
2. For each train, peek at the platform whose train departs earliest (Module 5 min-heap).
3. If that departure ≤ current arrival → **reuse** that platform (Module 6).
4. Otherwise → **allocate** a new platform.
5. Maximum simultaneous heap size = **minimum platforms required**.

**Time Complexity:** O(n log n) — dominated by sorting and heap operations.

---

## 📄 File Formats

**trains.txt**
```
3
T1 09:00 11:00
T2 09:30 12:00
T3 11:00 13:00
```

**allocation.txt**
```
# TrainID  Arrival  Departure  Platform
MIN_PLATFORMS 2
3
T1 09:00 11:00 1
T2 09:30 12:00 2
T3 11:00 13:00 1
```
| 👤 Team Member Name        | 🧩 Module / Responsibility            |
|---------------------------|--------------------------------------|
| AYUSHI DHIMAN             | Allocation & Output Module           |
| AVNEET KAUR DHILLON       | Sorting Module                       |
| STAVYA DHYANI             | Input and Data Module                |
| VANSHIKA AGARWAL          | Priority Queue Module                |
