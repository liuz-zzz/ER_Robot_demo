# ER系列机器人控制Demo

基于埃斯顿ER系列工业机器人API的C++控制示例程序。

## 文件结构

```
ERobotControl.h         # 机器人控制类头文件
RobotControl.cpp        # 机器人控制类实现
main.cpp                # 主程序示例
CMakeLists.txt          # CMake构建配置
README.md               # README
```

## 依赖项

1. **埃斯顿RemoteAPI库** - 需要从埃斯顿官方获取SDK
   - 头文件：`EstunRemoteApiLib.h`
   - 库文件：`libEstunRemoteApiLib.so` (Linux) 或 `EstunRemoteApiLib.dll` (Windows)

2. **C++11或更高版本**

## 编译方法

### 前置准备

1. 将埃斯顿SDK放置在项目目录下：
   ```
   ER_Robot/
   └── EstunRemoteApiLib/
       ├── include/
       │   └── EstunRemoteApiLib.h
       └── lib/
           └── libEstunRemoteApiLib.so
   ```

2. 根据实际SDK路径修改 `CMakeLists.txt` 中的路径

### 使用CMake编译

```bash
mkdir build
cd build
cmake ..
make
```

## 使用方法

### 1. 修改机器人IP地址

在 `main.cpp` 中修改连接IP：

```cpp
robot.connect("192.168.1.100");  // 改为你的机器人IP
```

### 2. 运行程序

```bash
./build/robot_demo
```

## RobotControl类接口说明

### 连接与初始化

```cpp
RobotControl robot;
robot.connect("192.168.1.100");  // 连接机器人
robot.enableRobot();              // 使能机器人（获取权限、上伺服、启动运动）
```

### 关节运动

```cpp
// 参数1: 6个关节角度（单位：度）
// 参数2: 速度百分比（0-100）
std::vector<double> joints = {0, -30, 60, 0, 90, 0};
robot.moveJoint(joints, 20);
```

### 笛卡尔直线运动

```cpp
// 参数1: 目标位姿 {x, y, z, a, b, c}（单位：mm, deg）
// 参数2: TCP线速度（单位：mm/s）
std::vector<double> target = {400, 0, 300, 180, 0, 0};
robot.moveLinear(target, 100);
```

### 笛卡尔圆弧运动

```cpp
// 参数1: 圆弧中间辅助点 {x, y, z, a, b, c}
// 参数2: 圆弧终点 {x, y, z, a, b, c}
// 参数3: TCP线速度（单位：mm/s）
std::vector<double> auxPoint = {450, 50, 300, 180, 0, 0};
std::vector<double> endPoint = {400, 100, 300, 180, 0, 0};
robot.moveCircular(auxPoint, endPoint, 80);
```

### 断开连接

```cpp
robot.disableRobot();  // 下使能（停止运动、下伺服、释放权限）
robot.disconnect();     // 断开连接
```

## 注意事项

## 参考文档

《ER系列工业机器人API使用手册》

## 作者

Liuz
