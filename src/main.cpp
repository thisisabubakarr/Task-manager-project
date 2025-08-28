#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "TaskManager.hpp"
#include "Utils.hpp"

static void pressEnter()
{
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static TaskPriority readPriority()
{
    while (true)
    {
        std::string p = utils::safeGetline("Enter Priority (High/Medium/Low): ");
        std::string pl = utils::toLower(p);
        if (pl == "high")
            return TaskPriority::High;
        if (pl == "medium")
            return TaskPriority::Medium;
        if (pl == "low")
            return TaskPriority::Low;
        std::cout << "Invalid priority. Try again.\n";
    }
}

static TaskStatus readStatus()
{
    while (true)
    {
        std::string s = utils::safeGetline("Enter Status (Pending/InProgress/Done): ");
        std::string sl = utils::toLower(s);
        if (sl == "pending")
            return TaskStatus::Pending;
        if (sl == "inprogress")
            return TaskStatus::InProgress;
        if (sl == "done")
            return TaskStatus::Done;
        std::cout << "Invalid status. Try again.\n";
    }
}

static TaskType readTaskType()
{
    while (true)
    {
        std::string t = utils::safeGetline("Select Task Type (1=Personal, 2=Work): ");
        if (t == "1")
            return TaskType::Personal;
        if (t == "2")
            return TaskType::Work;
        std::cout << "Invalid choice. Try again.\n";
    }
}

int main()
{
    TaskManager manager("data");
    manager.load();
    manager.startReminderLoop();

    std::string currentUser;

    std::cout << "Welcome to Smart Task Manager\n";
    while (true)
    {
        std::cout << "\n1. Register\n2. Login\n3. Exit\n>> ";
        std::string choice;
        std::getline(std::cin, choice);
        if (choice == "1")
        {
            std::string username = utils::safeGetline("Enter Username: ");
            std::string password = utils::safeGetline("Enter Password: ");
            std::string admin = utils::safeGetline("Is Admin? (y/N): ");
            std::string err;
            if (manager.registerUser(username, password, utils::toLower(admin) == "y", &err))
            {
                std::cout << "Registration successful!\n";
            }
            else
            {
                std::cout << "Registration failed: " << err << "\n";
            }
        }
        else if (choice == "2")
        {
            std::string username = utils::safeGetline("Enter Username: ");
            std::string password = utils::safeGetline("Enter Password: ");
            if (manager.authenticate(username, password))
            {
                currentUser = username;
                std::cout << "Login Successful!\n";
                // main menu
                while (!currentUser.empty())
                {
                    std::cout << "\nMain Menu:\n1. Create Task\n2. View Tasks\n3. Search Task\n4. Update Task\n5. Delete Task\n6. Sort Tasks\n7. Export Tasks\n8. Logout\n>> ";
                    std::string c;
                    std::getline(std::cin, c);
                    if (c == "1")
                    {
                        TaskType type = readTaskType();
                        std::string title;
                        while (true)
                        {
                            title = utils::safeGetline("Enter Task Title: ");
                            if (!title.empty())
                                break;
                            std::cout << "Title cannot be empty.\n";
                        }
                        std::string desc = utils::safeGetline("Enter Description: ");
                        std::tm due{};
                        while (true)
                        {
                            std::string dueStr = utils::safeGetline("Enter Due Date (YYYYMMDD or YYYYMMDDHHMM): ");
                            if (utils::parseDateTime(dueStr, due))
                                break;
                            std::cout << "Invalid date format. Try again.\n";
                        }
                        TaskPriority priority = readPriority();
                        std::string extra = (type == TaskType::Personal)
                                                ? utils::safeGetline("Enter Category (e.g., Home, Health): ")
                                                : utils::safeGetline("Enter Project (e.g., Alpha, Beta): ");
                        auto t = manager.createTask(type, currentUser, title, desc, due, priority, extra);
                        std::cout << "Task Created Successfully! ID #" << t->getId() << "\n";
                    }
                    else if (c == "2")
                    {
                        auto list = manager.listTasks(currentUser);
                        if (list.empty())
                            std::cout << "No tasks.\n";
                        for (auto *t : list)
                        {
                            std::cout << t->display() << "\n\n";
                        }
                    }
                    else if (c == "3")
                    {
                        std::cout << "Search by: 1) Keyword 2) ID 3) Priority\n>> ";
                        std::string s;
                        std::getline(std::cin, s);
                        if (s == "1")
                        {
                            std::string k = utils::safeGetline("Enter keyword: ");
                            auto res = manager.searchByKeyword(currentUser, k);
                            for (auto *t : res)
                                std::cout << t->display() << "\n\n";
                        }
                        else if (s == "2")
                        {
                            std::string idStr = utils::safeGetline("Enter ID: ");
                            int id = std::stoi(idStr);
                            auto *t = manager.getTaskById(id);
                            if (t && t->getOwner() == currentUser)
                                std::cout << t->display() << "\n";
                            else
                                std::cout << "Task not found.\n";
                        }
                        else if (s == "3")
                        {
                            TaskPriority p = readPriority();
                            auto res = manager.searchByPriority(currentUser, p);
                            for (auto *t : res)
                                std::cout << t->display() << "\n\n";
                        }
                    }
                    else if (c == "4")
                    {
                        std::string idStr = utils::safeGetline("Enter Task ID to update: ");
                        int id = std::stoi(idStr);
                        Task *t = manager.getTaskById(id);
                        if (!t || t->getOwner() != currentUser)
                        {
                            std::cout << "Task not found." << "\n";
                            continue;
                        }
                        std::cout << "Update: 1) Title 2) Description 3) Due Date 4) Priority 5) Status\n>> ";
                        std::string u;
                        std::getline(std::cin, u);
                        if (u == "1")
                        {
                            std::string v = utils::safeGetline("New Title: ");
                            if (v.empty())
                            {
                                std::cout << "Title cannot be empty.\n";
                                continue;
                            }
                            manager.updateTask(id, [&](Task &task)
                                               { task.setTitle(v); });
                        }
                        else if (u == "2")
                        {
                            std::string v = utils::safeGetline("New Description: ");
                            manager.updateTask(id, [&](Task &task)
                                               { task.setDescription(v); });
                        }
                        else if (u == "3")
                        {
                            std::tm tm{};
                            while (true)
                            {
                                std::string v = utils::safeGetline("New Due (YYYYMMDD or YYYYMMDDHHMM): ");
                                if (utils::parseDateTime(v, tm))
                                    break;
                                std::cout << "Invalid.\n";
                            }
                            manager.updateTask(id, [&](Task &task)
                                               { task.setDueDate(tm); });
                        }
                        else if (u == "4")
                        {
                            TaskPriority p = readPriority();
                            manager.updateTask(id, [&](Task &task)
                                               { task.setPriority(p); });
                        }
                        else if (u == "5")
                        {
                            TaskStatus s = readStatus();
                            manager.updateTask(id, [&](Task &task)
                                               { task.setStatus(s); });
                        }
                        std::cout << "Updated.\n";
                    }
                    else if (c == "5")
                    {
                        std::string idStr = utils::safeGetline("Enter Task ID to delete: ");
                        int id = std::stoi(idStr);
                        Task *t = manager.getTaskById(id);
                        if (!t || t->getOwner() != currentUser)
                        {
                            std::cout << "Task not found." << "\n";
                            continue;
                        }
                        if (manager.deleteTask(id))
                            std::cout << "Deleted.\n";
                        else
                            std::cout << "Delete failed.\n";
                    }
                    else if (c == "6")
                    {
                        std::cout << "Sort by: 1) Deadline 2) Priority 3) Creation Date\n>> ";
                        std::string s;
                        std::getline(std::cin, s);
                        std::vector<Task *> res;
                        if (s == "1")
                            res = manager.sortByDueDate(currentUser);
                        else if (s == "2")
                            res = manager.sortByPriority(currentUser);
                        else
                            res = manager.sortByCreationDate(currentUser);
                        for (auto *t : res)
                            std::cout << t->display() << "\n\n";
                    }
                    else if (c == "7")
                    {
                        std::cout << "Export format: 1) CSV 2) TXT\n>> ";
                        std::string s;
                        std::getline(std::cin, s);
                        std::string path = utils::safeGetline("Enter output path (e.g., export.csv): ");
                        bool ok = (s == "1") ? manager.exportCsv(path) : manager.exportTxt(path);
                        std::cout << (ok ? "Exported." : "Export failed.") << "\n";
                    }
                    else if (c == "8")
                    {
                        currentUser.clear();
                        std::cout << "Logged out.\n";
                    }
                    else
                    {
                        std::cout << "Invalid option." << "\n";
                    }
                }
            }
            else
            {
                std::cout << "Invalid credentials.\n";
            }
        }
        else if (choice == "3")
        {
            std::cout << "Goodbye!\n";
            break;
        }
        else
        {
            std::cout << "Invalid choice.\n";
        }
    }

    manager.stopReminderLoop();
    return 0;
}