#pragma once

#include <string>
#include <list>
#include <unordered_map>
#include <vector>
#include "Task.hpp"
#include "User.hpp"

class StorageProvider
{
    std::string baseDir;

public:
    explicit StorageProvider(std::string baseDir);
    bool ensureDataDir();
    bool loadUsers(std::unordered_map<std::string, User> &users);
    bool saveUsers(const std::unordered_map<std::string, User> &users);
    bool loadTasks(std::list<std::unique_ptr<Task>> &tasks);
    bool saveTasks(const std::list<std::unique_ptr<Task>> &tasks);
    bool exportTasksCsv(const std::list<std::unique_ptr<Task>> &tasks, const std::string &path);
    bool exportTasksTxt(const std::list<std::unique_ptr<Task>> &tasks, const std::string &path);
    std::string usersFilePath() const;
    std::string tasksFilePath() const;
};