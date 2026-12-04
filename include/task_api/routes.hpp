#pragma once

#include "crow.h"
#include "task_api/task_store.hpp"

namespace task_api
{

// Registra todas las rutas de la API en la aplicación.
void register_routes(crow::SimpleApp& app, TaskStore& store);

}  // namespace task_api
