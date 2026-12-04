#include "task_api/task_store.hpp"

namespace task_api
{

std::vector<Task> TaskStore::list() const
{
    std::lock_guard lock(mutex_);

    std::vector<Task> result;
    result.reserve(tasks_.size());
    for (const auto& [id, task] : tasks_)
    {
        result.push_back(task);
    }
    return result;
}

std::optional<Task> TaskStore::find(int id) const
{
    std::lock_guard lock(mutex_);

    auto it = tasks_.find(id);
    if (it == tasks_.end())
    {
        return std::nullopt;
    }
    return it->second;
}

Task TaskStore::create(Task task)
{
    std::lock_guard lock(mutex_);

    task.id = next_id_++;
    tasks_[task.id] = task;
    return task;
}

std::optional<Task> TaskStore::replace(int id, Task task)
{
    std::lock_guard lock(mutex_);

    auto it = tasks_.find(id);
    if (it == tasks_.end())
    {
        return std::nullopt;
    }
    task.id = id;
    it->second = task;
    return task;
}

std::optional<Task> TaskStore::patch(int id, const TaskPatch& changes)
{
    std::lock_guard lock(mutex_);

    auto it = tasks_.find(id);
    if (it == tasks_.end())
    {
        return std::nullopt;
    }

    Task& task = it->second;
    if (changes.title)
    {
        task.title = *changes.title;
    }
    if (changes.description)
    {
        task.description = *changes.description;
    }
    if (changes.completed)
    {
        task.completed = *changes.completed;
    }
    return task;
}

bool TaskStore::remove(int id)
{
    std::lock_guard lock(mutex_);

    return tasks_.erase(id) > 0;
}

}  // namespace task_api
