#include "RobotControl.h"
#include <iostream>

int main() {
    // 创建机器人控制对象
    RobotControl robot;
    
    // 1. 连接机器人
    if (!robot.connect("127.0.0.1")) {
        std::cerr << "连接失败！" << std::endl;
        return -1;
    }
    
    // 2. 使能机器人
    if (!robot.enableRobot()) {
        std::cerr << "机器人使能失败！" << std::endl;
        return -1;
    }
    
    // 3. 关节运动示例 - 移动到指定关节角度
    std::vector<double> jointAngles = {0, -30, 60, 0, 90, 0}; // 单位：度
    if (robot.moveJoint(jointAngles, 20)) { // 20%速度
        std::cout << "关节运动完成！" << std::endl;
    }
    
    // 4. 笛卡尔空间直线运动示例
    std::vector<double> targetPos1 = {400, 0, 300, 180, 0, 0}; // {x, y, z, a, b, c}
    if (robot.moveLinear(targetPos1, 100)) { // 100 mm/s
        std::cout << "直线运动完成！" << std::endl;
    }
    
    // 5. 笛卡尔空间圆弧运动示例
    // 当前位置 -> 辅助点 -> 目标点 形成圆弧
    std::vector<double> auxPoint = {450, 50, 300, 180, 0, 0};    // 圆弧中间点
    std::vector<double> targetPos2 = {400, 100, 300, 180, 0, 0}; // 圆弧终点
    if (robot.moveCircular(auxPoint, targetPos2, 80)) { // 80 mm/s
        std::cout << "圆弧运动完成！" << std::endl;
    }
    
    // 6. 下使能并断开连接
    robot.disableRobot();
    robot.disconnect();
    
    return 0;
}
