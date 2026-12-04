#include <cstdlib>
#include <iostream>
#include <string>

#include "crow.h"
#include "task_api/routes.hpp"
#include "task_api/task_store.hpp"

namespace
{

int failures = 0;

void check(bool condition, const char* description)
{
    if (!condition)
    {
        std::cerr << "FALLO: " << description << '\n';
        ++failures;
    }
}

// Simula una petición HTTP sin levantar el servidor
crow::response send(crow::SimpleApp& app, crow::HTTPMethod method, const std::string& url,
                    const std::string& body = "")
{
    crow::request req;
    req.method = method;
    req.url = url;
    req.body = body;

    crow::response res;
    app.handle_full(req, res);
    return res;
}

}  // namespace

int main()
{
    using crow::HTTPMethod;

    crow::SimpleApp app;
    app.loglevel(crow::LogLevel::Warning);
    task_api::TaskStore store;
    task_api::register_routes(app, store);
    app.validate();

    // GET /
    {
        auto res = send(app, HTTPMethod::Get, "/");
        check(res.code == 200, "GET / devuelve 200");
        check(res.body == "Hello world", "GET / devuelve 'Hello world'");
    }

    // GET /tasks sin tareas
    {
        auto res = send(app, HTTPMethod::Get, "/tasks");
        check(res.code == 200, "GET /tasks devuelve 200");
        check(crow::json::load(res.body).size() == 0, "GET /tasks empieza vacío");
    }

    // POST /tasks
    {
        auto res = send(app, HTTPMethod::Post, "/tasks", R"({"title": "Comprar pan"})");
        auto json = crow::json::load(res.body);
        check(res.code == 201, "POST /tasks devuelve 201");
        check(json["id"].i() == 1, "POST /tasks asigna id 1");
        check(json["title"].s() == "Comprar pan", "POST /tasks guarda el title");
        check(json["description"].s() == "", "POST /tasks pone description vacía por defecto");
        check(!json["completed"].b(), "POST /tasks pone completed a false por defecto");
        check(res.get_header_value("Location") == "/tasks/1", "POST /tasks devuelve la cabecera Location");
    }

    // POST /tasks con datos incorrectos
    {
        auto res = send(app, HTTPMethod::Post, "/tasks", R"({"description": "sin título"})");
        check(res.code == 400, "POST /tasks sin title devuelve 400");

        res = send(app, HTTPMethod::Post, "/tasks", "esto no es JSON");
        check(res.code == 400, "POST /tasks con JSON inválido devuelve 400");

        res = send(app, HTTPMethod::Post, "/tasks", R"({"title": "x", "completed": "sí"})");
        check(res.code == 400, "POST /tasks con completed no booleano devuelve 400");

        res = send(app, HTTPMethod::Post, "/tasks", R"({"title": ""})");
        check(res.code == 400, "POST /tasks con title vacío devuelve 400");
    }

    // GET /tasks/<id>
    {
        auto res = send(app, HTTPMethod::Get, "/tasks/1");
        check(res.code == 200, "GET /tasks/1 devuelve 200");
        check(crow::json::load(res.body)["title"].s() == "Comprar pan", "GET /tasks/1 devuelve la tarea");

        res = send(app, HTTPMethod::Get, "/tasks/99");
        check(res.code == 404, "GET /tasks/99 devuelve 404");
    }

    // GET /tasks con una tarea
    {
        auto res = send(app, HTTPMethod::Get, "/tasks");
        check(crow::json::load(res.body).size() == 1, "GET /tasks devuelve 1 tarea");
    }

    // PATCH /tasks/<id>: solo cambia completed
    {
        auto res = send(app, HTTPMethod::Patch, "/tasks/1", R"({"completed": true})");
        auto json = crow::json::load(res.body);
        check(res.code == 200, "PATCH /tasks/1 devuelve 200");
        check(json["completed"].b(), "PATCH /tasks/1 marca completed");
        check(json["title"].s() == "Comprar pan", "PATCH /tasks/1 no toca el title");

        res = send(app, HTTPMethod::Patch, "/tasks/99", R"({"completed": true})");
        check(res.code == 404, "PATCH /tasks/99 devuelve 404");
    }

    // PUT /tasks/<id>: sustituye la tarea completa
    {
        auto res = send(app, HTTPMethod::Put, "/tasks/1", R"({"title": "Comprar leche"})");
        auto json = crow::json::load(res.body);
        check(res.code == 200, "PUT /tasks/1 devuelve 200");
        check(json["id"].i() == 1, "PUT /tasks/1 mantiene el id");
        check(json["title"].s() == "Comprar leche", "PUT /tasks/1 cambia el title");
        check(!json["completed"].b(), "PUT /tasks/1 restablece completed");

        res = send(app, HTTPMethod::Put, "/tasks/1", R"({"completed": true})");
        check(res.code == 400, "PUT /tasks/1 sin title devuelve 400");

        res = send(app, HTTPMethod::Put, "/tasks/99", R"({"title": "x"})");
        check(res.code == 404, "PUT /tasks/99 devuelve 404");
    }

    // DELETE /tasks/<id>
    {
        auto res = send(app, HTTPMethod::Delete, "/tasks/1");
        check(res.code == 204, "DELETE /tasks/1 devuelve 204");

        res = send(app, HTTPMethod::Get, "/tasks/1");
        check(res.code == 404, "GET /tasks/1 tras borrar devuelve 404");

        res = send(app, HTTPMethod::Delete, "/tasks/1");
        check(res.code == 404, "DELETE /tasks/1 por segunda vez devuelve 404");
    }

    if (failures == 0)
    {
        std::cout << "Todos los tests pasan\n";
    }
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
