#include "crow.h"
#include "task_api/routes.hpp"
#include "task_api/task_store.hpp"

int main()
{
    crow::SimpleApp app;
    task_api::TaskStore store;

    task_api::register_routes(app, store);

    app.port(18080).multithreaded().run();
}
