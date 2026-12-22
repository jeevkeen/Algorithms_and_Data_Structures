create_executable_project(AllTests)
target_link_libraries(
    AllTests gtest gtest_main EasyExample StackOnMassLib
    QueueOnMassLib ListLib StackOnListLib QueueOnListLib
    DoubleLinkedListLib)
target_include_directories(
    AllTests PRIVATE
    ${CMAKE_SOURCE_DIR}/lib_easy_example
    ${CMAKE_SOURCE_DIR}/StackOnMassLib
    ${CMAKE_SOURCE_DIR}/QueueOnMassLib
    ${CMAKE_SOURCE_DIR}/ListLib
    ${CMAKE_SOURCE_DIR}/StackOnListLib
    ${CMAKE_SOURCE_DIR}/QueueOnListLib
    ${CMAKE_SOURCE_DIR}/DoubleLinkedListLib)
add_test(NAME AllTests COMMAND AllTests)