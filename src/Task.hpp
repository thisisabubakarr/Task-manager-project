#pragma once

#include <string>
#include <memory>
#include <sstream>
#include <iomanip>
#include <ctime>
#include "Utils.hpp"

enum class TaskPriority
{
    Low = 1,
    Medium = 2,
    High = 3
};

enum class TaskStatus
{
    Pending = 0,
    InProgress = 1,
    Done = 2
};

enum class TaskType
{
    Base = 0,
    Personal = 1,
    Work = 2
};

class Task
{
protected:
    int id;
    std::string title;
    std::string description;
    std::tm dueDate{};
    TaskPriority priority;
    TaskStatus status;
    std::time_t createdAt;
    std::string ownerUsername;

public:
    Task(int id,
         const std::string &title,
         const std::string &description,
         const std::tm &dueDate,
         TaskPriority priority,
         TaskStatus status,
         std::time_t createdAt,
         const std::string &ownerUsername)
        : id(id), title(title), description(description), dueDate(dueDate), priority(priority), status(status), createdAt(createdAt), ownerUsername(ownerUsername) {}

    virtual ~Task() = default;

    int getId() const { return id; }
    const std::string &getTitle() const { return title; }
    const std::string &getDescription() const { return description; }
    std::tm getDueDate() const { return dueDate; }
    TaskPriority getPriority() const { return priority; }
    TaskStatus getStatus() const { return status; }
    std::time_t getCreatedAt() const { return createdAt; }
    const std::string &getOwner() const { return ownerUsername; }

    void setTitle(const std::string &t) { title = t; }
    void setDescription(const std::string &d) { description = d; }
    void setDueDate(const std::tm &tm) { dueDate = tm; }
    void setPriority(TaskPriority p) { priority = p; }
    void setStatus(TaskStatus s) { status = s; }

    virtual TaskType getType() const { return TaskType::Base; }
    virtual std::string typeName() const { return "Base"; }

    virtual std::string display() const
    {
        std::ostringstream oss;
        oss << "[" << typeName() << "] #" << id << " | " << title
            << "\n  Owner: " << ownerUsername
            << "\n  Description: " << description
            << "\n  Due: " << utils::formatDateTime(dueDate)
            << " | Priority: " << priorityToString(priority)
            << " | Status: " << statusToString(status)
            << "\n  Created: " << utils::formatDateTime(utils::from_time_t(createdAt));
        return oss.str();
    }

    virtual std::string serializeCsv() const
    {
        // id,type,title,description,duedate(YYYYMMDDHHMM),priority,status,createdAt,owner
        std::ostringstream oss;
        oss << id << "," << static_cast<int>(getType()) << "," << escapeCsv(title) << "," << escapeCsv(description)
            << "," << formatDueDateCompact(dueDate) << "," << static_cast<int>(priority)
            << "," << static_cast<int>(status) << "," << createdAt << "," << escapeCsv(ownerUsername);
        return oss.str();
    }

    static std::string escapeCsv(const std::string &field)
    {
        bool needQuotes = field.find(',') != std::string::npos || field.find('"') != std::string::npos || field.find('\n') != std::string::npos;
        if (!needQuotes)
            return field;
        std::string result = field;
        std::string::size_type pos = 0;
        while ((pos = result.find('"', pos)) != std::string::npos)
        {
            result.insert(pos, 1, '"');
            pos += 2;
        }
        return '"' + result + '"';
    }

    static std::string formatDueDateCompact(const std::tm &tm)
    {
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y%m%d%H%M");
        return oss.str();
    }

    static std::tm parseCompact(const std::string &compact)
    {
        std::tm tm{};
        std::istringstream iss(compact);
        iss >> std::get_time(&tm, "%Y%m%d%H%M");
        return tm;
    }

    static std::unique_ptr<Task> deserializeCsv(const std::string &line);

    static std::string priorityToString(TaskPriority p)
    {
        switch (p)
        {
        case TaskPriority::Low:
            return "Low";
        case TaskPriority::Medium:
            return "Medium";
        case TaskPriority::High:
            return "High";
        }
        return "Unknown";
    }

    static std::string statusToString(TaskStatus s)
    {
        switch (s)
        {
        case TaskStatus::Pending:
            return "Pending";
        case TaskStatus::InProgress:
            return "InProgress";
        case TaskStatus::Done:
            return "Done";
        }
        return "Unknown";
    }
};

class PersonalTask : public Task
{
    std::string category;

public:
    PersonalTask(int id,
                 const std::string &title,
                 const std::string &description,
                 const std::tm &dueDate,
                 TaskPriority priority,
                 TaskStatus status,
                 std::time_t createdAt,
                 const std::string &ownerUsername,
                 const std::string &category)
        : Task(id, title, description, dueDate, priority, status, createdAt, ownerUsername), category(category) {}

    TaskType getType() const override { return TaskType::Personal; }
    std::string typeName() const override { return "Personal"; }
    const std::string &getCategory() const { return category; }
    void setCategory(const std::string &c) { category = c; }

    std::string display() const override
    {
        return Task::display() + "\n  Category: " + category;
    }

    std::string serializeCsv() const override
    {
        return Task::serializeCsv() + "," + escapeCsv(category);
    }
};

class WorkTask : public Task
{
    std::string project;

public:
    WorkTask(int id,
             const std::string &title,
             const std::string &description,
             const std::tm &dueDate,
             TaskPriority priority,
             TaskStatus status,
             std::time_t createdAt,
             const std::string &ownerUsername,
             const std::string &project)
        : Task(id, title, description, dueDate, priority, status, createdAt, ownerUsername), project(project) {}

    TaskType getType() const override { return TaskType::Work; }
    std::string typeName() const override { return "Work"; }
    const std::string &getProject() const { return project; }
    void setProject(const std::string &p) { project = p; }

    std::string display() const override
    {
        return Task::display() + "\n  Project: " + project;
    }

    std::string serializeCsv() const override
    {
        return Task::serializeCsv() + "," + escapeCsv(project);
    }
};