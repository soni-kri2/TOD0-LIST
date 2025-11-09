# C++ Command Line Todo List

A simple but powerful command-line todo list application written in C++. This project demonstrates the use of basic C++ features including vectors, structs, file I/O, and string manipulation.

## Features

- ✅ Add tasks with:
  - Title (required)
  - Description (optional)
  - Due date (optional, YYYY-MM-DD format)
- 📝 List all tasks or only incomplete tasks
- ✓ Mark tasks as complete/incomplete
- 🔄 Edit existing tasks
- 🗑️ Delete tasks
- 🔍 Search tasks by keyword
- 💾 Automatic save/load of tasks
- 📅 Sort tasks by due date

## Prerequisites

- C++ compiler with C++17 support (e.g., g++, MSVC)
- Basic command line knowledge

## Building the Project

### On Windows (with MinGW):
```powershell
g++ -std=c++17 -o todo.exe todo.cpp
```

### On Linux/macOS:
```bash
g++ -std=c++17 -o todo todo.cpp
```

## Running the Program

### On Windows:
```powershell
.\todo.exe
```

### On Linux/macOS:
```bash
./todo
```

## Using the Program

When you run the program, you'll see this menu:
```
=== TO-DO LIST MENU ===
1. Add task
2. List all tasks
3. List only incomplete tasks
4. Toggle complete/incomplete
5. Edit task
6. Delete task
7. Search tasks
8. Sort by due date
9. Exit
```

### Basic Usage

1. **Adding a Task**
   - Select option 1
   - Enter title (required)
   - Optionally add description
   - Optionally add due date (YYYY-MM-DD format)

2. **Viewing Tasks**
   - Option 2: See all tasks
   - Option 3: See only incomplete tasks

3. **Managing Tasks**
   - Option 4: Toggle task completion status
   - Option 5: Edit task details
   - Option 6: Delete a task
   - Option 7: Search for specific tasks
   - Option 8: Sort tasks by due date

### Data Storage

Tasks are automatically saved to `tasks.txt` in the program directory. This file:
- Is created automatically when you add your first task
- Loads automatically when you start the program
- Uses a simple `|`-separated format for data storage

## Task Format

Tasks are displayed in this format:
```
[1] [ ] Sample task (Due: 2025-11-10)
    This is a description
```

Where:
- First number is the task ID
- [ ] means incomplete, [x] means complete
- Due date is shown if provided
- Description is shown on the next line (if provided)

## Technical Details

- Written in C++17
- Uses STL containers (vector)
- File I/O for persistence
- Simple text-based interface
- No external dependencies

## Project Structure

- `todo.cpp` - Main source file containing all functionality
- `tasks.txt` - Data file (created automatically)
- `README.md` - This documentation file

## Future Improvements

Potential enhancements could include:
- Priority levels for tasks
- Categories/tags
- Due date reminders
- Multiple task lists
- Color-coded output
- Export to different formats