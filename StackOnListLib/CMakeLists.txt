create_project_lib(StackOnListLib)

target_include_directories(StackOnListLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(StackOnListLib PUBLIC ListLib)
