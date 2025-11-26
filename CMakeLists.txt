cmake_minimum_required(VERSION 3.10)
project(LooksMaxGym LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# Use MySQL Connector/C++ package
find_package(mysql-concpp REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/*.h")

add_executable(LooksMaxGym ${SOURCES})

# Link against MySQL Connector
target_link_libraries(LooksMaxGym PRIVATE
    mysql::concpp
)

# Include dirs automatically provided by package
target_include_directories(LooksMaxGym PRIVATE
    ${mysql-concpp_INCLUDE_DIRS}
)
