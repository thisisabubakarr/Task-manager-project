#include "Task.hpp"
#include <vector>

static std::vector<std::string> splitCsv(const std::string &line)
{
    std::vector<std::string> result;
    std::string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i)
    {
        char c = line[i];
        if (inQuotes)
        {
            if (c == '"')
            {
                if (i + 1 < line.size() && line[i + 1] == '"')
                {
                    current.push_back('"');
                    ++i;
                }
                else
                {
                    inQuotes = false;
                }
            }
            else
            {
                current.push_back(c);
            }
        }
        else
        {
            if (c == '"')
            {
                inQuotes = true;
            }
            else if (c == ',')
            {
                result.push_back(current);
                current.clear();
            }
            else
            {
                current.push_back(c);
            }
        }
    }
    result.push_back(current);
    return result;
}

std::unique_ptr<Task> Task::deserializeCsv(const std::string &line)
{
    auto fields = splitCsv(line);
    // id,type,title,description,duedate,priority,status,createdAt,owner,[extra]
    if (fields.size() < 9)
        return nullptr;
    int id = std::stoi(fields[0]);
    int typeInt = std::stoi(fields[1]);
    std::string title = fields[2];
    std::string description = fields[3];
    std::tm due = Task::parseCompact(fields[4]);
    TaskPriority priority = static_cast<TaskPriority>(std::stoi(fields[5]));
    TaskStatus status = static_cast<TaskStatus>(std::stoi(fields[6]));
    std::time_t createdAt = static_cast<std::time_t>(std::stoll(fields[7]));
    std::string owner = fields[8];
    TaskType type = static_cast<TaskType>(typeInt);
    if (type == TaskType::Personal)
    {
        std::string category = fields.size() > 9 ? fields[9] : "General";
        return std::make_unique<PersonalTask>(id, title, description, due, priority, status, createdAt, owner, category);
    }
    else if (type == TaskType::Work)
    {
        std::string project = fields.size() > 9 ? fields[9] : "General";
        return std::make_unique<WorkTask>(id, title, description, due, priority, status, createdAt, owner, project);
    }
    return std::make_unique<Task>(id, title, description, due, priority, status, createdAt, owner);
}