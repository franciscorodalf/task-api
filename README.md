# task-api

API REST en C++ con [Crow](https://crowcpp.org).

## Estructura

```
task-api/
├── CMakeLists.txt
├── include/task_api/   # Headers (.hpp)
│   ├── routes.hpp
│   ├── task.hpp        # Modelo Task
│   └── task_store.hpp  # Almacén de tareas en memoria
├── src/                # Implementación (.cpp)
│   ├── main.cpp        # Arranca el servidor
│   ├── routes.cpp      # Rutas de la API
│   └── task_store.cpp
└── tests/
    ├── CMakeLists.txt
    └── test_routes.cpp
```

## Requisitos

```bash
brew install cmake crow
```

## Compilar y ejecutar

```bash
cmake -S . -B build
cmake --build build
./build/task_api
```

El servidor escucha en `http://localhost:18080`.

## Endpoints

| Método | Ruta | Descripción | Respuesta |
|---|---|---|---|
| GET | `/tasks` | Lista todas las tareas | 200 |
| GET | `/tasks/{id}` | Devuelve una tarea | 200, 404 |
| POST | `/tasks` | Crea una tarea (`title` obligatorio) | 201, 400 |
| PUT | `/tasks/{id}` | Sustituye la tarea completa (`title` obligatorio) | 200, 400, 404 |
| PATCH | `/tasks/{id}` | Cambia solo los campos enviados | 200, 400, 404 |
| DELETE | `/tasks/{id}` | Borra una tarea | 204, 404 |

Una tarea tiene esta forma:

```json
{ "id": 1, "title": "Comprar pan", "description": "", "completed": false }
```

Las tareas se guardan en memoria, así que se pierden al reiniciar el servidor.

Ejemplo:

```bash
curl -X POST localhost:18080/tasks -d '{"title": "Comprar pan"}'
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```
