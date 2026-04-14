cmake_minimum_required(VERSION 3.10)
project(csv_to_sql)

set(CMAKE_CXX_STANDARD 17)

add_executable(csv_to_sql 
    main.cpp 
    lexer.cpp 
    parser.cpp 
    codegen.cpp
)
