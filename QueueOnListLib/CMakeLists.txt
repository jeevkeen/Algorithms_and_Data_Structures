create_project_lib(QueueOnListLib)

target_include_directories(QueueOnListLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(QueueOnListLib PUBLIC ListLib)
