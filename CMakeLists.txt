cmake_minimum_required(VERSION 3.16) 
project(OPC_client CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Encontra a biblioteca instalada pelo vcpkg
find_package(open62541 CONFIG REQUIRED)

# 2. Define o executável
add_executable(OPC_client src/main.cpp) 

# 3. Vincula a biblioteca
target_link_libraries(OPC_client PRIVATE open62541::open62541)