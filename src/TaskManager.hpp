#pragma once

#include <list>
#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include "Task.hpp"
#include "User.hpp"
#include "Storage.hpp"

class TaskManager
{
    std::list<std::unique_ptr<Task>> tasks;  // linked list
    std::unordered_map<int, Task *> idIndex; // fast ID lookup
    std::unordered_map<std::string, User> users;
    StorageProvider storage;
    std::atomic<bool> reminderRunning{false};
    std::thread reminderThread;
    std::mutex tasksMutex;
    int nextId = 1;

public:
    explicit TaskManager(const std::string &dataDir);
    ~TaskManager();

    bool load();
    bool save();

    // Auth
    bool registerUser(const std::string &username, const std::string &password, bool isAdmin = false, std::string *error = nullptr);
    bool authenticate(const std::string &username, const std::string &password);

    // Tasks
    Task *createTask(TaskType type,
                     const std::string &owner,
                     const std::string &title,
                     const std::string &description,
                     const std::tm &due,
                     TaskPriority priority,
                     const std::string &extra);

    std::vector<Task *> listTasks(const std::string &owner) const;
    Task *getTaskById(int id) const;
    bool updateTask(int id, const std::function<void(Task &)> &updater);
    bool deleteTask(int id);

    // Search & Sort
    std::vector<Task *> searchByKeyword(const std::string &owner, const std::string &keyword) const;
    std::vector<Task *> searchByPriority(const std::string &owner, TaskPriority p) const;
    std::vector<Task *> sortByDueDate(const std::string &owner) const;  // bubble sort
    std::vector<Task *> sortByPriority(const std::string &owner) const; // bubble sort
    std::vector<Task *> sortByCreationDate(const std::string &owner) const;

    // Export
    bool exportCsv(const std::string &path);
    bool exportTxt(const std::string &path);

    // Reminders
    void startReminderLoop();
    void stopReminderLoop();
};