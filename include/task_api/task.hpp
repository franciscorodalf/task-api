#pragma once

#include <optional>
#include <string>

namespace task_api
{

struct Task
{
    int id = 0;
    std::string title;
    std::string description;
    bool completed = false;
};

// Campos opcionales que envía el cliente. Solo se cambian los que vienen informados.
struct TaskPatch
{
    std::optional<std::string> title;
    std::optional<std::string> description;
    std::optional<bool> completed;
};

}  // namespace task_api
