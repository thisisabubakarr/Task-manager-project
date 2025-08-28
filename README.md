# Smart Task Management System (Console, C++)

A console-based task manager demonstrating Programming Fundamentals, OOP, DSA, file-based persistence, and asynchronous reminders.

## Build (Windows, MSVC)

- Open "x64 Native Tools Command Prompt for VS"
- Navigate to the project root
- Compile:

```
cl /std:c++17 /EHsc src\main.cpp src\TaskManager.cpp src\Storage.cpp src\Task.cpp /Fe:task_manager.exe
```

## Build (Windows, MinGW g++)

```
g++ -std=c++17 -O2 -o task_manager src/main.cpp src/TaskManager.cpp src/Storage.cpp src/Task.cpp
```

## Build (Linux/macOS)

```
g++ -std=c++17 -O2 -o task_manager src/main.cpp src/TaskManager.cpp src/Storage.cpp src/Task.cpp
```

## Run

```
./task_manager
```

Data is stored in the `data/` folder as CSV files (`users.csv`, `tasks.csv`). The app automatically creates the folder on first run.

## Features

- Users can register/login; passwords stored as hashed (non-cryptographic demo)
- Create, list, search, update, delete tasks
- OOP: `Task` base class with `PersonalTask`, `WorkTask` derived
- DSA: linked list storage, hash map for ID index, bubble sort for ordering, linear search for keywords
- Async reminder thread prints notifications for tasks due within the next hour
- Export to CSV or TXT

## Notes

- Date format: `YYYYMMDD` or `YYYYMMDDHHMM` (local time)
- This is a console-only application.
