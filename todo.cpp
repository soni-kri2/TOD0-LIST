#include <bits/stdc++.h>
using namespace std;

struct Task {
    int id;
    string title;
    string description;
    string due;       // simple due date as string (e.g., "2025-11-10")
    bool completed;
};

// Global container for simplicity
vector<Task> tasks;
const string DATA_FILE = "tasks.txt";

// Utility: trim whitespace
static inline string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    size_t b = s.find_last_not_of(" \t\r\n");
    if (a == string::npos) return "";
    return s.substr(a, b - a + 1);
}

// Save tasks to file (simple '|' separated format)
void saveTasks() {
    ofstream ofs(DATA_FILE);
    if (!ofs) {
        cerr << "Warning: cannot open data file for writing.\n";
        return;
    }
    for (const auto &t : tasks) {
        // Replace any '|' in strings (very simple sanitization)
        string title = t.title;
        string desc = t.description;
        for (char &c : title) if (c == '|') c = '/';
        for (char &c : desc) if (c == '|') c = '/';

        ofs << t.id << '|' 
            << (t.completed ? 1 : 0) << '|' 
            << title << '|' 
            << desc << '|' 
            << t.due << '\n';
    }
    ofs.close();
}

// Load tasks from file
void loadTasks() {
    tasks.clear();
    ifstream ifs(DATA_FILE);
    if (!ifs) return; // no file yet, that's OK

    string line;
    while (getline(ifs, line)) {
        if (trim(line).empty()) continue;
        stringstream ss(line);
        string idStr, compStr, title, desc, due;

        // read separated by '|'
        if (!getline(ss, idStr, '|')) continue;
        if (!getline(ss, compStr, '|')) continue;
        if (!getline(ss, title, '|')) continue;
        if (!getline(ss, desc, '|')) continue;
        if (!getline(ss, due)) due = "";

        Task t;
        try {
            t.id = stoi(idStr);
        } catch(...) { t.id = 0; }
        t.completed = (compStr == "1");
        t.title = trim(title);
        t.description = trim(desc);
        t.due = trim(due);
        tasks.push_back(t);
    }
    ifs.close();
}

// Find next id (max existing id + 1)
int nextId() {
    int mx = 0;
    for (auto &t : tasks) if (t.id > mx) mx = t.id;
    return mx + 1;
}

// Add new task
void addTask() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush newline
    cout << "Enter title: ";
    string title; getline(cin, title);
    title = trim(title);
    if (title.empty()) {
        cout << "Title cannot be empty. Aborting add.\n";
        return;
    }
    cout << "Enter description (optional): ";
    string desc; getline(cin, desc);
    cout << "Enter due date (optional, format YYYY-MM-DD): ";
    string due; getline(cin, due);

    Task t;
    t.id = nextId();
    t.title = title;
    t.description = desc;
    t.due = due;
    t.completed = false;
    tasks.push_back(t);
    saveTasks();
    cout << "Task added with id " << t.id << ".\n";
}

// Print one task
void printTask(const Task &t) {
    cout << "[" << t.id << "] "
         << (t.completed ? "[x] " : "[ ] ")
         << t.title;
    if (!t.due.empty()) cout << " (Due: " << t.due << ")";
    cout << "\n";
    if (!t.description.empty()) cout << "    " << t.description << "\n";
}

// List tasks (option to show completed as well)
void listTasks(bool showCompleted=true, bool showOnlyIncomplete=false) {
    if (tasks.empty()) {
        cout << "No tasks found.\n";
        return;
    }
    // sort by id for display
    vector<Task> order = tasks;
    sort(order.begin(), order.end(), [](const Task &a, const Task &b){ return a.id < b.id; });

    for (const auto &t : order) {
        if (!showCompleted && t.completed) continue;
        if (showOnlyIncomplete && t.completed) continue;
        printTask(t);
    }
}

// Toggle complete/incomplete
void toggleComplete() {
    cout << "Enter task id to toggle complete: ";
    int id; if (!(cin >> id)) { cin.clear(); cin.ignore(10000,'\n'); cout<<"Invalid id\n"; return; }
    for (auto &t : tasks) {
        if (t.id == id) {
            t.completed = !t.completed;
            cout << "Task " << id << (t.completed ? " marked complete.\n" : " marked incomplete.\n");
            saveTasks();
            return;
        }
    }
    cout << "Task id not found.\n";
}

// Delete task
void deleteTask() {
    cout << "Enter task id to delete: ";
    int id; if (!(cin >> id)) { cin.clear(); cin.ignore(10000,'\n'); cout<<"Invalid id\n"; return; }
    auto it = remove_if(tasks.begin(), tasks.end(), [&](const Task &t){ return t.id == id; });
    if (it != tasks.end()) {
        tasks.erase(it, tasks.end());
        cout << "Deleted task " << id << ".\n";
        saveTasks();
    } else {
        cout << "Task id not found.\n";
    }
}

// Edit task
void editTask() {
    cout << "Enter task id to edit: ";
    int id; if (!(cin >> id)) { cin.clear(); cin.ignore(10000,'\n'); cout<<"Invalid id\n"; return; }
    for (auto &t : tasks) {
        if (t.id == id) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Current title: " << t.title << "\nNew title (leave empty to keep): ";
            string newTitle; getline(cin, newTitle);
            newTitle = trim(newTitle);
            if (!newTitle.empty()) t.title = newTitle;

            cout << "Current description: " << t.description << "\nNew description (leave empty to keep): ";
            string newDesc; getline(cin, newDesc);
            if (!trim(newDesc).empty()) t.description = newDesc;

            cout << "Current due: " << t.due << "\nNew due (YYYY-MM-DD or leave empty to keep): ";
            string newDue; getline(cin, newDue);
            if (!trim(newDue).empty()) t.due = newDue;

            cout << "Completed? (y/n, leave empty to keep): ";
            string ans; getline(cin, ans);
            if (!trim(ans).empty()) {
                if (ans == "y" || ans == "Y") t.completed = true;
                else if (ans == "n" || ans == "N") t.completed = false;
            }
            saveTasks();
            cout << "Task updated.\n";
            return;
        }
    }
    cout << "Task id not found.\n";
}

// Search tasks by keyword in title/description
void searchTasks() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter keyword to search: ";
    string kw; getline(cin, kw);
    kw = trim(kw);
    if (kw.empty()) { cout << "Empty keyword.\n"; return; }
    bool found = false;
    for (const auto &t : tasks) {
        string lowTitle = t.title; string lowDesc = t.description;
        // lowercase simple
        transform(lowTitle.begin(), lowTitle.end(), lowTitle.begin(), ::tolower);
        transform(lowDesc.begin(), lowDesc.end(), lowDesc.begin(), ::tolower);
        string lowKw = kw; transform(lowKw.begin(), lowKw.end(), lowKw.begin(), ::tolower);
        if (lowTitle.find(lowKw) != string::npos || lowDesc.find(lowKw) != string::npos) {
            printTask(t);
            found = true;
        }
    }
    if (!found) cout << "No matching tasks.\n";
}

// Simple sorting option (by id or due date)
void sortByDueDate() {
    sort(tasks.begin(), tasks.end(), [](const Task &a, const Task &b){
        if (a.due.empty() && b.due.empty()) return a.id < b.id;
        if (a.due.empty()) return false;
        if (b.due.empty()) return true;
        return a.due < b.due; // lexicographic YYYY-MM-DD works well
    });
    saveTasks();
    cout << "Tasks sorted by due date.\n";
}

void showMenu() {
    cout << "\n=== TO-DO LIST MENU ===\n";
    cout << "1. Add task\n";
    cout << "2. List all tasks\n";
    cout << "3. List only incomplete tasks\n";
    cout << "4. Toggle complete/incomplete\n";
    cout << "5. Edit task\n";
    cout << "6. Delete task\n";
    cout << "7. Search tasks\n";
    cout << "8. Sort by due date\n";
    cout << "9. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    loadTasks();
    int choice = 0;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }
        switch (choice) {
            case 1: addTask(); break;
            case 2: listTasks(true, false); break;
            case 3: listTasks(true, true); break;
            case 4: toggleComplete(); break;
            case 5: editTask(); break;
            case 6: deleteTask(); break;
            case 7: searchTasks(); break;
            case 8: sortByDueDate(); break;
            case 9: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid option.\n";
        }
    }
    return 0;
}