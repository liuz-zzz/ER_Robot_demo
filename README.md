# 埃斯顿ER系列机器人控制Demo

基于埃斯顿ER系列工业机器人RemoteAPI的C++控制示例程序,提供关节运动、直线运动、圆弧运动等基础控制功能。

## 项目结构

## 依赖项

1. **埃斯顿RemoteAPI SDK** (需从埃斯顿官方获取)
   - 头文件: `EstunRemoteApiLib.h`, `EstunRemoteApiLib_struct.h`
   - 库文件: `EstunRemoteApiLib-vc140-x64.lib` (Visual Studio 2015+)
   - 运行时: `EstunRemoteApiLib-vc140-x64.dll`

2. **编译环境**
   - CMake 3.10+
   - C++11或更高版本
   - Visual Studio 2015或更高版本 (Windows)

## 编译方法

### Windows (Visual Studio)

参考API手册

## 使用方法

### 1. 基础示例 (main.cpp)

```cpp
#include "RobotControl.h"

int main() {
    RobotControl robot;
    
    // 1. 连接机器人 (修改为实际IP地址)
    if (!robot.connect("192.168.1.100")) {
        return -1;
    }
    
    // 2. 使能机器人
    if (!robot.enableRobot()) {
        return -1;
    }
    
    // 3. 关节运动
    std::vector<double> joints = {0, -30, 60, 0, 90, 0};
    robot.moveJoint(joints, 20);  // 20%速度
    
    // 4. 直线运动
    std::vector<double> target = {400, 0, 300, 180, 0, 0};
    robot.moveLinear(target, 100);  // 100 mm/s
    
    // 5. 圆弧运动
    std::vector<double> aux = {450, 50, 300, 180, 0, 0};
    std::vector<double> end = {400, 100, 300, 180, 0, 0};
    robot.moveCircular(aux, end, 80);  // 80 mm/s
    
    // 6. 断开连接
    robot.disableRobot();
    robot.disconnect();
    
    return 0;
}
```

### 2. 运行程序

参考API手册

## API接口说明

### RobotControl类

#### 连接管理

| 方法 | 说明 | 参数 | 返回值 |
|------|------|------|--------|
| `connect(ip)` | 连接机器人 | `ip`: 机器人IP地址 | `bool`: 成功/失败 |
| `disconnect()` | 断开连接 | - | `void` |
| `enableRobot()` | 使能机器人(获取权限、上伺服、启动运动) | - | `bool`: 成功/失败 |
| `disableRobot()` | 下使能(停止运动、下伺服、释放权限) | - | `bool`: 成功/失败 |

#### 运动控制

| 方法 | 说明 | 参数 | 返回值 |
|------|------|------|--------|
| `moveJoint(angles, speed)` | 关节空间运动 | `angles`: 6个关节角度(度)<br>`speed`: 速度百分比(0-100) | `bool`: 成功/失败 |
| `moveLinear(pos, speed)` | 笛卡尔空间直线运动 | `pos`: {x,y,z,a,b,c}(mm,度)<br>`speed`: TCP线速度(mm/s) | `bool`: 成功/失败 |
| `moveCircular(aux, end, speed)` | 笛卡尔空间圆弧运动 | `aux`: 圆弧辅助点<br>`end`: 圆弧终点<br>`speed`: TCP线速度(mm/s) | `bool`: 成功/失败 |
| `getCurrentJoints()` | 获取当前关节坐标 | - | `vector<double>`: 关节角度 |

### 坐标系说明

- **关节坐标**: 6个关节角度值,单位:度
- **笛卡尔坐标**: `{x, y, z, a, b, c}`
  - `x, y, z`: 位置坐标,单位:毫米(mm)
  - `a, b, c`: 姿态角度,单位:度(deg)



## 作者

Liuz

**License**: 仅供学习和研究使用
