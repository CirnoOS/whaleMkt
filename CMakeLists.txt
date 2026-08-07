cmake_minimum_required(VERSION 3.15)

project(whaleMkt)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# source
# aux_source_directory(src/app APP_SRC) // 不推荐
set(APP_SRC
    ${PROJECT_SOURCE_DIR}/src/app/main.cpp
)

# include 
include_directories(${CMAKE_SOURCE_DIR}/include)

# lib_making
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
# 一个库需要多个.cpp源文件,多个库需要多个set分别指定,所以也要多个add_library
set(LIB_SRC
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/color.cpp
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/user.cpp
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/admin.cpp  
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/globals.cpp
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/buyer.cpp    
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/seller.cpp 
    ${PROJECT_SOURCE_DIR}/src/lib/mylib/goods.cpp         
)
add_library(mylib SHARED ${LIB_SRC})


# executable
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

add_executable(main ${APP_SRC})

# lib_linking
# link_directories(${PROJECT_SOURCE_DIR}/lib) // 不推荐
# find_library(TOOLS tools ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(
    main
    PUBLIC mylib
)