cmake_minimum_required(VERSION 3.10)
project(ER_Robot_Control)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置MSVC编译器使用UTF-8编码
if(MSVC)
    add_compile_options(/utf-8)
endif()

# 添加埃斯顿API库的头文件路径
include_directories(${CMAKE_SOURCE_DIR}/EstunRemoteApiLib/x64/include)

# 添加埃斯顿API库的库文件路径
link_directories(${CMAKE_SOURCE_DIR}/EstunRemoteApiLib/x64/lib)

# 添加源文件
add_executable(robot_demo 
    main.cpp
    RobotControl.cpp
)

# 链接埃斯顿API库 (vc140对应Visual Studio 2015及以上版本)
target_link_libraries(robot_demo EstunRemoteApiLib-vc140-x64)