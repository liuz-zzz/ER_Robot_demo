cmake_minimum_required(VERSION 3.10)
project(ER_Robot_Control)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 目前没有这两个文件，需要买机器人才给
# 添加埃斯顿API库的头文件路径
include_directories(${CMAKE_SOURCE_DIR}/EstunRemoteApiLib/include)

# 添加埃斯顿API库的库文件路径
link_directories(${CMAKE_SOURCE_DIR}/EstunRemoteApiLib/lib)

# 添加源文件
add_executable(robot_demo 
    main.cpp
    RobotControl.cpp
)

# 链接埃斯顿API库
target_link_libraries(robot_demo EstunRemoteApiLib)

