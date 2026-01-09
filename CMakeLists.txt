cmake_minimum_required (VERSION 3.2)
project(UDPSystem)
# add_definitions(-w)
# add_definitions(-DDEBUG)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_compile_options(-O0)

find_package(Threads REQUIRED)
find_package(Curses REQUIRED)

include_directories(client comm data_pool lib/include myjson server window connection_pool)
include_directories(comm data_pool lib/include myjson server)
aux_source_directory (client client_SRC)
aux_source_directory(connection_pool connection_pool_SRC)
aux_source_directory (comm comm_SRC)
aux_source_directory (data_pool data_pool_SRC)
aux_source_directory (myjson myjson_SRC)
aux_source_directory (server server_SRC)
aux_source_directory (window window_SRC)
# add_executable(connection_pool_test connection_pool_test.cpp ${connection_pool_SRC})
# target_link_libraries(connection_pool_test Threads::Threads)
# target_link_libraries(connection_pool_test mysqlclient)
# target_link_libraries(connection_pool_test gtest gtest_main)



# enable_testing()
# add_test(NAME connection_pool_test COMMAND connection_pool_test)

add_executable (chatServer chatServer.cpp ${server_SRC} ${comm_SRC} ${connection_pool_SRC} ${myjson_SRC})
target_link_libraries(chatServer PRIVATE Threads::Threads mysqlclient)

add_executable (chatClient chatClientMain.cpp ${client_SRC} ${comm_SRC} ${data_pool_SRC} ${myjson_SRC} ${window_SRC})
target_link_libraries(chatClient PRIVATE Threads::Threads ncurses)