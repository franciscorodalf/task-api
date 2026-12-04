cmake_minimum_required(VERSION 3.20)
project(task_api VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Crow (brew install crow)
find_package(Crow REQUIRED)

# Lógica de la API como librería, para poder usarla también en los tests
add_library(task_api_lib
    src/routes.cpp
    src/task_store.cpp
)
target_include_directories(task_api_lib PUBLIC include)
target_link_libraries(task_api_lib PUBLIC Crow::Crow)

# Ejecutable del servidor
add_executable(task_api src/main.cpp)
target_link_libraries(task_api PRIVATE task_api_lib)

enable_testing()
add_subdirectory(tests)
