#pragma once

#include <iostream>
#include <vector>
#include <thread> // 暂时没用
#include <chrono>
// 引入埃斯顿API头文件
#include "EstunRemoteApiLib/EstunRemoteApiLib.h"

using namespace EstunRobot;

class RobotControl {
public:
    RobotControl();
    ~RobotControl();

    // 连接机器人
    bool connect(std::string ip);

    // 断开连接
    void disconnect();

    // 机器人使能与启动
    bool enableRobot();

    // 下使能与停止
    bool disableRobot();

    // 关节运动
    // jointAngles: 6个关节角度 (单位: 度)
    // speedPercent: 速度百分比 (0-100)
    bool moveJoint(std::vector<double> jointAngles, double speedPercent);

    // 直线运动
    // targetPos: 空间坐标 {x, y, z, a, b, c} (单位: mm, deg)
    // lineSpeed: TCP线速度 (单位: mm/s)
    bool moveLinear(std::vector<double> targetPos, double lineSpeed);

    // 圆弧运动
    // auxPos: 中间经过点 (圆弧上的点)
    // targetPos: 目标终点
    // lineSpeed: TCP线速度
    bool moveCircular(std::vector<double> auxPos, std::vector<double> targetPos, double lineSpeed);

    // 获取当前关节坐标
    std::vector<double> getCurrentJoints();

private:
    EstunRemoteApiLib* m_api;
    E_ROB_PERMIT m_permit;
    bool m_isConnected;

    // 错误检查辅助函数
    bool checkApiError();
};