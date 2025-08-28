#include "TaskManager.hpp"
#include <algorithm>
#include <iostream>

TaskManager::TaskManager(const std::string &dataDir) : storage(dataDir) {}

TaskManager::~TaskManager()
{
    stopReminderLoop();
    save();
}

bool TaskManager::load()
{
    storage.ensureDataDir();
    storage.loadUsers(users);
    tasks.clear();
    idIndex.clear();
    storage.loadTasks(tasks);
    // rebuild index and nextId
    int maxId = 0;
    for (auto &ptr : tasks)
    {
        idIndex[ptr->getId()] = ptr.get();
        maxId = std::max(maxId, ptr->getId());
    }
    nextId = maxId + 1;
    return true;
}

bool TaskManager::save()
{
    bool ok1 = storage.saveUsers(users);
    bool ok2 = storage.saveTasks(tasks);
    return ok1 && ok2;
}

bool TaskManager::registerUser(const std::string &username, const std::string &password, bool isAdmin, std::string *error)
{
    if (username.empty() || password.empty())
    {
        if (error)
            *error = "Username and password cannot be empty.";
        return false;
    }
    if (users.find(username) != users.end())
    {
        if (error)
            *error = "Username already exists.";
        return false;
    }
    users.emplace(username, User(username, utils::hashPassword(password), isAdmin));
    save();
    return true;
}

bool TaskManager::authenticate(const std::string &username, const std::string &password)
{
    auto it = users.find(username);
    if (it == users.end())
        return false;
    return it->second.getPasswordHash() == utils::hashPassword(password);
}

Task *TaskManager::createTask(TaskType type, const std::string &owner, const std::string &title, const std::string &description, const std::tm &due, TaskPriority priority, const std::string &extra)
{
    std::lock_guard<std::mutex> lock(tasksMutex);
    int id = nextId++;
    std::time_t now = std::time(nullptr);
    std::unique_ptr<Task> ptr;
    switch (type)
    {
    case TaskType::Personal:
        ptr = std::make_unique<PersonalTask>(id, title, description, due, priority, TaskStatus::Pending, now, owner, extra);
        break;
    case TaskType::Work:
        ptr = std::make_unique<WorkTask>(id, title, description, due, priority, TaskStatus::Pending, now, owner, extra);
        break;
    default:
        ptr = std::make_unique<Task>(id, title, description, due, priority, TaskStatus::Pending, now, owner);
    }
    Task *raw = ptr.get();
    tasks.push_back(std::move(ptr));
    idIndex[id] = raw;
    save();
    return raw;
}

std::vector<Task *> TaskManager::listTasks(const std::string &owner) const
{
    std::vector<Task *> result;
    for (const auto &ptr : tasks)
        if (ptr->getOwner() == owner)
            result.push_back(ptr.get());
    return result;
}

Task *TaskManager::getTaskById(int id) const
{
    auto it = idIndex.find(id);
    return it == idIndex.end() ? nullptr : it->second;
}

bool TaskManager::updateTask(int id, const std::function<void(Task &)> &updater)
{
    std::lock_guard<std::mutex> lock(tasksMutex);
    Task *t = getTaskById(id);
    if (!t)
        return false;
    updater(*t);
    save();
    return true;
}

bool TaskManager::deleteTask(int id)
{
    std::lock_guard<std::mutex> lock(tasksMutex);
    for (auto it = tasks.begin(); it != tasks.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            idIndex.erase(id);
            tasks.erase(it);
            save();
            return true;
        }
    }
    return false;
}

std::vector<Task *> TaskManager::searchByKeyword(const std::string &owner, const std::string &keyword) const
{
    std::string key = utils::toLower(keyword);
    std::vector<Task *> result;
    for (const auto &ptr : tasks)
    {
        if (ptr->getOwner() != owner)
            continue;
        std::string t = utils::toLower(ptr->getTitle());
        std::string d = utils::toLower(ptr->getDescription());
        if (t.find(key) != std::string::npos || d.find(key) != std::string::npos)
            result.push_back(ptr.get());
    }
    return result;
}

std::vector<Task *> TaskManager::searchByPriority(const std::string &owner, TaskPriority p) const
{
    std::vector<Task *> result;
    for (const auto &ptr : tasks)
        if (ptr->getOwner() == owner && ptr->getPriority() == p)
            result.push_back(ptr.get());
    return result;
}

static void bubbleSort(std::vector<Task *> &arr, const std::function<bool(Task *, Task *)> &cmp)
{
    bool swapped = true;
    std::size_t n = arr.size();
    while (swapped)
    {
        swapped = false;
        for (std::size_t i = 1; i < n; ++i)
        {
            if (cmp(arr[i], arr[i - 1]))
            {
                std::swap(arr[i], arr[i - 1]);
                swapped = true;
            }
        }
        if (n > 0)
            --n;
    }
}

std::vector<Task *> TaskManager::sortByDueDate(const std::string &owner) const
{
    auto list = listTasks(owner);
    bubbleSort(list, [](Task *a, Task *b)
               { return std::difftime(utils::to_time_t_utc(a->getDueDate()), utils::to_time_t_utc(b->getDueDate())) < 0; });
    return list;
}

std::vector<Task *> TaskManager::sortByPriority(const std::string &owner) const
{
    auto list = listTasks(owner);
    bubbleSort(list, [](Task *a, Task *b)
               { return static_cast<int>(a->getPriority()) > static_cast<int>(b->getPriority()); });
    return list;
}

std::vector<Task *> TaskManager::sortByCreationDate(const std::string &owner) const
{
    auto list = listTasks(owner);
    bubbleSort(list, [](Task *a, Task *b)
               { return a->getCreatedAt() < b->getCreatedAt(); });
    return list;
}

bool TaskManager::exportCsv(const std::string &path) { return storage.exportTasksCsv(tasks, path); }
bool TaskManager::exportTxt(const std::string &path) { return storage.exportTasksTxt(tasks, path); }

void TaskManager::startReminderLoop()
{
    if (reminderRunning.load())
        return;
    reminderRunning = true;
    reminderThread = std::thread([this]
                                 {
		while (reminderRunning.load()) {
			std::this_thread::sleep_for(std::chrono::seconds(30));
			std::time_t now = std::time(nullptr);
			std::time_t oneHourLater = now + 3600;
			std::lock_guard<std::mutex> lock(tasksMutex);
			for (const auto &ptr : tasks) {
				if (ptr->getStatus() == TaskStatus::Done) continue;
				std::time_t due = utils::to_time_t_utc(ptr->getDueDate());
				if (due >= now && due <= oneHourLater) {
					std::cout << "\n[Reminder] Task #" << ptr->getId() << " ('" << ptr->getTitle() << "') is due by " << utils::formatDateTime(ptr->getDueDate()) << "\n> ";
				}
			}
		} });
}

void TaskManager::stopReminderLoop()
{
    if (!reminderRunning.load())
        return;
    reminderRunning = false;
    if (reminderThread.joinable())
        reminderThread.join();
}