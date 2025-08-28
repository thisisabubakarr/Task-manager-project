#include "Storage.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

StorageProvider::StorageProvider(std::string baseDir) : baseDir(std::move(baseDir)) {}

bool StorageProvider::ensureDataDir()
{
    try
    {
        if (!fs::exists(baseDir))
        {
            fs::create_directories(baseDir);
        }
        return true;
    }
    catch (...)
    {
        return false;
    }
}

std::string StorageProvider::usersFilePath() const { return (fs::path(baseDir) / "users.csv").string(); }
std::string StorageProvider::tasksFilePath() const { return (fs::path(baseDir) / "tasks.csv").string(); }

bool StorageProvider::loadUsers(std::unordered_map<std::string, User> &users)
{
    ensureDataDir();
    std::ifstream in(usersFilePath());
    if (!in.is_open())
        return true; // no users yet
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        User u = User::fromCsv(line);
        users[u.getUsername()] = u;
    }
    return true;
}

bool StorageProvider::saveUsers(const std::unordered_map<std::string, User> &users)
{
    ensureDataDir();
    std::ofstream out(usersFilePath(), std::ios::trunc);
    if (!out.is_open())
        return false;
    for (const auto &pair : users)
    {
        out << pair.second.serializeCsv() << "\n";
    }
    return true;
}

bool StorageProvider::loadTasks(std::list<std::unique_ptr<Task>> &tasks)
{
    ensureDataDir();
    std::ifstream in(tasksFilePath());
    if (!in.is_open())
        return true;
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        auto task = Task::deserializeCsv(line);
        if (task)
            tasks.push_back(std::move(task));
    }
    return true;
}

bool StorageProvider::saveTasks(const std::list<std::unique_ptr<Task>> &tasks)
{
    ensureDataDir();
    std::ofstream out(tasksFilePath(), std::ios::trunc);
    if (!out.is_open())
        return false;
    for (const auto &ptr : tasks)
    {
        out << ptr->serializeCsv() << "\n";
    }
    return true;
}

bool StorageProvider::exportTasksCsv(const std::list<std::unique_ptr<Task>> &tasks, const std::string &path)
{
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open())
        return false;
    out << "id,type,title,description,duedate,priority,status,createdAt,owner,extra" << "\n";
    for (const auto &ptr : tasks)
    {
        out << ptr->serializeCsv() << "\n";
    }
    return true;
}

bool StorageProvider::exportTasksTxt(const std::list<std::unique_ptr<Task>> &tasks, const std::string &path)
{
    std::ofstream out(path, std::ios::trunc);
    if (!out.is_open())
        return false;
    for (const auto &ptr : tasks)
    {
        out << ptr->display() << "\n\n";
    }
    return true;
}