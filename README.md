# Interactive Quiz App (C++ / Qt6)

A desktop quiz application built with **C++17** and **Qt6 Widgets**, featuring user authentication, role-based access (Admin / Player), file-based persistence, multiple game modes, and an in-game progression economy.

## Key Features
* **Three Game Modes:** Normal (linear), Timed (15s per question, `1.5x` coin bonus), and Endless.
* **In-Game Economy & Shop:** Earn coins and spend them to upgrade player rank (`Novice` -> `Apprentice` -> `Master`).
* **Admin Panel:** Manage Multiple Choice and True/False questions and edit user accounts.

## My Contribution (Team Project)
I designed and implemented the **player progression system and in-game economy** (`Player.h` / `Player.cpp`):
* Implemented multiple inheritance combining base player state with the `IShopCustomer` interface (`spendCoins()`).
* Overloaded the postfix `operator++` (`(*user)++`) to handle rank upgrades inside the shop logic.
* Overloaded `addCoins()` to support standard rewards and Timed Mode bonus multipliers.

## How to Build
```bash
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/compiler ..
cmake --build .
```
