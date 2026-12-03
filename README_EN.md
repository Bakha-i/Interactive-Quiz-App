# 🎓 Inha Quiz App - C++ OOP Project

Welcome to the **Inha Quiz App**! This is a complete Quiz application built using C++ and the Qt6 framework. It features user authentication, role-based access (Admin/Student), file-based data storage, and a dynamic progression system. 

This documentation will help our team understand the architecture and explain the project clearly during our presentation.

---

## 🚀 Key Gameplay Features
* **Three Game Modes:** * **Normal:** Standard linear progression.
  * **Timed:** 15 seconds per question with a 1.5x coin bonus!
  * **Endless:** Questions loop indefinitely for endless practice.
* **In-Game Economy & Shop:** Players earn coins and can spend them to upgrade their Rank.
* **Rank Evolution System:** As players rank up, they receive evolving visual titles (Novice 🥚 -> Apprentice 🐣 -> Master 🦅, etc.).
* **Achievements:** Milestone tracking for earning coins.
* **Admin Panel:** Complete control to manage Multiple Choice/True False questions and edit user credentials.

---

## 💡 Core OOP Concepts (Crucial for Presentation)
Our project fully satisfies the course guidelines by implementing the following Object-Oriented principles:

1. **Classes & Objects:** Every question, player, and window is instantiated from a class blueprint.
2. **Encapsulation:** Sensitive data (like `password`, `coins`) is kept `private` and accessed strictly through public getters/setters.
3. **Inheritance (Hierarchical & Multiple):** * *Hierarchical:* We have a base `Question` class. Both `MultipleChoiceQuestion` and `TrueFalseQuestion` inherit from it.
   * *Multiple:* The `Player` class inherits from a base `Player` structure AND an `IShopCustomer` interface.
4. **Polymorphism:** The `GameManager` treats any question as a generic `Question*`. The `getOptions()` method is dynamically resolved at runtime, allowing the UI to adapt without knowing the specific question type.
5. **Overloading (Operator & Function):** * *Operator Overloading:* We overloaded `operator++` (`(*user)++`) to handle Rank Upgrades in the shop.
   * *Function Overloading:* We have two `addCoins()` functions—one standard, and one that accepts a `bonusMultiplier` for Timed Mode.
6. **Exception Handling:** We created a custom exception class, `GameException`. If a database file is missing or corrupted, the program safely catches this exception and alerts the user rather than crashing.
7. **Templates:** Used in `GameManager` for the `ObjectPool<T>`, ensuring safe memory management.

---

## 🏗 Project Architecture (MVC Pattern)
1. **Models (Data):** The `Question`, `MultipleChoiceQuestion`, `TrueFalseQuestion`, and `Player` classes. 
2. **Controller (Logic):** The `GameManager` class. It loads/saves files, calculates answers, and acts as the bridge between data and the screen.
3. **Views (UI):** `LoginWindow`, `MainWindow`, and `AdminWindow` built with Qt6.

---

## 📂 File Breakdown & Data Formats

### Data Files (`data/` folder)
We use File Handling (`ifstream`/`ofstream`) instead of a heavy SQL database.
* **`users.txt`:** `username|password|isAdmin|coins|rank|passed_ids`
* **`questions.txt`:** * *Multiple Choice format:* `id|correct|text|optA|optB|optC|optD`
  * *True/False format:* `id|correct|text|TF`

---

## 🎯 How to Answer During the Presentation?

1. **"Where did you use Operator Overloading?"**
   * *Answer:* "In the `Player` class. We overloaded the postfix `operator++`. When a user buys a rank upgrade in the shop, the UI simply calls `(*user)++` and the backend automatically handles the rank calculation."

2. **"Why use Polymorphism for the questions?"**
   * *Answer:* "It makes the code scalable. Our `MainWindow` just calls `getOptions()`. It doesn't care if it's a Multiple Choice or True/False question; Polymorphism ensures the correct options (or True/False buttons) are loaded at runtime."

3. **"How do you handle errors like missing files?"**
   * *Answer:* "We implemented Custom Exception Handling. We created a `GameException` class. When `GameManager` fails to open a file, it throws this custom exception, which the UI catches to display a safe warning box."