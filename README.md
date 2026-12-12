# Programming I — Laboratory 10: Data Structures (C++)

A university project developed for the **Programming I** laboratory course at the Faculty of Applied Mathematics, Silesian University of Technology (Department of Artificial Intelligence Modeling).

This repository contains C++ implementations focusing on data structures (`struct`), scoped enumerations (`enum class`), dynamic containers (`std::vector`), and multi-file project organization.

---

## 📋 Task Progress

- [x] **Task 1:** Game Collection Management System (with a custom interactive console menu)
- [ ] **Task 2:** Single-Variable Function Optimization (Grid Search & Adaptive Grid Search algorithms) — *planned*

---

## 🏗️ Code Architecture Overview

The entry point (`Data-Structures.cpp`) separates the laboratory assignments into modular functions (`task1()` and `task2()`), allowing easy switching and testing of each part independently:

![Main file structure with folded task1 and task2 functions](assets/main_structure.png)

---

## 🎮 Task 1: Game Collection System (Completed)

A console application designed to manage a library of PC and console video games. In addition to the core requirements, the project features a custom Terminal User Interface (TUI) module built with the Windows API, enabling arrow-key navigation and active item highlighting.

### 🖥️ Console Preview

![Console application preview](assets/console_preview.png)

### ✨ Key Features
* **Collection Management:** Add new games to the library and delete existing titles (case-insensitive search).
* **Browsing & Filtering:** View detailed information for a selected game, display the entire library, or filter games by platform (`PC`, `PS4`, `PS5`, `Xbox`, `Switch`).
* **Sorting:** Sort the entire collection in ascending order by price using `std::sort`.
* **Collection Statistics:**
  * Calculate the total monetary value of the collection (in PLN).
  * Compute the average game price.
  * Find the cheapest and the most expensive games.
  * Count the number of games available on each platform (`std::count_if`).
* **Interactive Console Menu:** Navigate smoothly through menus using the `Up`/`Down` arrow keys and confirm selections with `ENTER`.

---

## 📈 Task 2: Function Optimization (Planned)

The second part of the laboratory will focus on implementing numerical algorithms to find the minimum of a single-variable function over a given interval $[a, b]$ using function pointers inside structures:
* **Grid Search Method**
* **Adaptive Grid Search Method** (iterative search space narrowing)

---

## 🗂️ Project Structure

```text
├── Data-Structures.cpp   # Program entry point (main), task wrappers (task1, task2), and initial data
├── gameCollection.h      # Definitions of Platform enum, Game & GameCollection structs, and declarations
├── gameCollection.cpp    # Implementation of collection operations, statistics, and menu action handlers
├── actionMenu.h          # Declarations for console cursor manipulation and interactive menu rendering
└── actionMenu.cpp        # Implementation of keyboard navigation and TUI rendering (Windows API)
```

---

## 🛠️ Requirements & Compilation

Because the interactive menu relies on `<Windows.h>` and `<conio.h>` for real-time cursor positioning and keyboard input, the project is intended to be compiled and run on **Windows**.

### Compilation (Visual Studio / MSVC)
1. Open the solution file (`.sln`) in Visual Studio.
2. Ensure the C++ Language Standard is set to **C++11** or higher (**C++17** recommended).
3. Build and run the project (`Ctrl + F5`).

### Compilation (MinGW / g++)
```bash
g++ -std=c++17 Data-Structures.cpp gameCollection.cpp actionMenu.cpp -o GameCollection.exe
./GameCollection.exe
```

---

## 🕹️ Controls

* **`↑` / `↓` (Up / Down Arrow Keys)** — Navigate through menu actions, game lists, and platform choices.
* **`ENTER`** — Confirm the selected option.
* **Keyboard Input** — Enter game details (title, distributor, release year, price) or search queries.