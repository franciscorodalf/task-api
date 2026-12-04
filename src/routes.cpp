#include "task_api/routes.hpp"

#include <string>

namespace task_api
{

namespace
{

crow::json::wvalue to_json(const Task& task)
{
    crow::json::wvalue json;
    json["id"] = task.id;
    json["title"] = task.title;
    json["description"] = task.description;
    json["completed"] = task.completed;
    return json;
}

crow::response error_response(int code, const std::string& message)
{
    crow::json::wvalue json;
    json["error"] = message;
    return crow::response(code, std::move(json));
}

crow::response not_found(int id)
{
    return error_response(404, "No existe la tarea " + std::to_string(id));
}

struct ParsedBody
{
    TaskPatch fields;
    std::string error;  // vacío si el cuerpo es válido
};

// Lee title, description y completed del cuerpo JSON y comprueba sus tipos.
// Los campos que no vienen se quedan sin valor.
ParsedBody parse_body(const crow::request& req)
{
    ParsedBody result;

    auto body = crow::json::load(req.body);
    if (!body || body.t() != crow::json::type::Object)
    {
        result.error = "El cuerpo debe ser un objeto JSON";
        return result;
    }

    if (body.has("title"))
    {
        if (body["title"].t() != crow::json::type::String)
        {
            result.error = "'title' debe ser un texto";
            return result;
        }
        result.fields.title = std::string(body["title"].s());
        if (result.fields.title->empty())
        {
            result.error = "'title' no puede estar vacío";
            return result;
        }
    }

    if (body.has("description"))
    {
        if (body["description"].t() != crow::json::type::String)
        {
            result.error = "'description' debe ser un texto";
            return result;
        }
        result.fields.description = std::string(body["description"].s());
    }

    if (body.has("completed"))
    {
        auto type = body["completed"].t();
        if (type != crow::json::type::True && type != crow::json::type::False)
        {
            result.error = "'completed' debe ser true o false";
            return result;
        }
        result.fields.completed = body["completed"].b();
    }

    return result;
}

// Para POST y PUT: title es obligatorio y el resto toma su valor por defecto.
Task task_from_fields(const TaskPatch& fields)
{
    Task task;
    task.title = fields.title.value_or("");
    task.description = fields.description.value_or("");
    task.completed = fields.completed.value_or(false);
    return task;
}

}  // namespace

void register_routes(crow::SimpleApp& app, TaskStore& store)
{
    CROW_ROUTE(app, "/")([](){
        return "Hello world";
    });

    // GET /tasks: lista todas las tareas
    CROW_ROUTE(app, "/tasks").methods(crow::HTTPMethod::Get)([&store](){
        crow::json::wvalue::list items;
        for (const Task& task : store.list())
        {
            items.push_back(to_json(task));
        }
        return crow::response(200, crow::json::wvalue(items));
    });

    // GET /tasks/<id>: devuelve una tarea
    CROW_ROUTE(app, "/tasks/<int>").methods(crow::HTTPMethod::Get)([&store](int id){
        auto task = store.find(id);
        if (!task)
        {
            return not_found(id);
        }
        return crow::response(200, to_json(*task));
    });

    // POST /tasks: crea una tarea
    CROW_ROUTE(app, "/tasks").methods(crow::HTTPMethod::Post)([&store](const crow::request& req){
        auto parsed = parse_body(req);
        if (!parsed.error.empty())
        {
            return error_response(400, parsed.error);
        }
        if (!parsed.fields.title)
        {
            return error_response(400, "'title' es obligatorio");
        }

        Task created = store.create(task_from_fields(parsed.fields));

        crow::response res(201, to_json(created));
        res.set_header("Location", "/tasks/" + std::to_string(created.id));
        return res;
    });

    // PUT /tasks/<id>: sustituye la tarea completa
    CROW_ROUTE(app, "/tasks/<int>").methods(crow::HTTPMethod::Put)([&store](const crow::request& req, int id){
        auto parsed = parse_body(req);
        if (!parsed.error.empty())
        {
            return error_response(400, parsed.error);
        }
        if (!parsed.fields.title)
        {
            return error_response(400, "'title' es obligatorio");
        }

        auto updated = store.replace(id, task_from_fields(parsed.fields));
        if (!updated)
        {
            return not_found(id);
        }
        return crow::response(200, to_json(*updated));
    });

    // PATCH /tasks/<id>: cambia solo los campos enviados
    CROW_ROUTE(app, "/tasks/<int>").methods(crow::HTTPMethod::Patch)([&store](const crow::request& req, int id){
        auto parsed = parse_body(req);
        if (!parsed.error.empty())
        {
            return error_response(400, parsed.error);
        }

        auto updated = store.patch(id, parsed.fields);
        if (!updated)
        {
            return not_found(id);
        }
        return crow::response(200, to_json(*updated));
    });

    // DELETE /tasks/<id>: borra una tarea
    CROW_ROUTE(app, "/tasks/<int>").methods(crow::HTTPMethod::Delete)([&store](int id){
        if (!store.remove(id))
        {
            return not_found(id);
        }
        return crow::response(204);
    });
}

}  // namespace task_api
