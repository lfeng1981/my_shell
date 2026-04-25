cmake_minimum_required(VERSION 3.10)
project(bingo_shell CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_BINARY_DIR}/bin)
find_package(Threads REQUIRED)
add_executable(bingo_shell bingo_shell.cpp)
target_link_libraries(bingo_shell
    PRIVATE
    Threads::Threads
)
add_executable(my_help help.cpp)
set_target_properties(my_help PROPERTIES OUTPUT_NAME "help")
add_executable(echo echo.cpp)
add_executable(clear chear.cpp)
