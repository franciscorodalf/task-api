#pragma once

#include <map>
#include <mutex>
#include <optional>
#include <vector>

#include "task_api/task.hpp"

namespace task_api
{

// Almacén de tareas en memoria. Es seguro usarlo desde varios hilos.
class TaskStore
{
public:
    std::vector<Task> list() const;
    std::optional<Task> find(int id) const;

    // Guarda una tarea nueva y le asigna un id (se ignora task.id).
    Task create(Task task);

    // Sustituye todos los campos de la tarea. Devuelve nullopt si no existe.
    std::optional<Task> replace(int id, Task task);

    // Cambia solo los campos informados en changes. Devuelve nullopt si no existe.
    std::optional<Task> patch(int id, const TaskPatch& changes);

    // Devuelve false si la tarea no existía.
    bool remove(int id);

private:
    mutable std::mutex mutex_;
    std::map<int, Task> tasks_;
    int next_id_ = 1;
};

}  // namespace task_api
