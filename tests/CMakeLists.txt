add_executable(test_routes test_routes.cpp)
target_link_libraries(test_routes PRIVATE task_api_lib)

add_test(NAME test_routes COMMAND test_routes)
