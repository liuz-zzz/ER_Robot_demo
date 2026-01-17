#include "RobotControl.h"

RobotControl::RobotControl() {
    // 创建API实例
    m_api = new EstunRemoteApiLib();
    m_isConnected = false;
}

RobotControl::~RobotControl() {
    if (m_isConnected) {
        disableRobot();
        disconnect();
    }
    if (m_api) {
        delete m_api;
        // 防止野指针
        m_api = nullptr;
    }
}

bool RobotControl::connect(std::string ip) {
    // 连接服务器
    if (m_api->connectToServer(ip.c_str())) {
        std::cout << "Connected to Robot: " << ip << std::endl;
        m_isConnected = true;
        return true;
    }
    std::cerr << "Failed to connect!" << std::endl;
    return false;
}

void RobotControl::disconnect() {
    if (m_api) {
        m_api->disConnect(); 
        m_isConnected = false;
        std::cout << "Disconnected." << std::endl;
    }
}

bool RobotControl::enableRobot() {
    if (!m_isConnected) return false;

    // 清除可能存在的错误
    if (m_api->E_GetErrorId() != 0) {
        m_api->E_ClearError();
        std::cout << "Errors cleared." << std::endl;
    }

    // 申请控制权限
    m_permit = m_api->E_AcquirePermit();
    if (m_permit.m_mainctrlcode <= 1) { // 权限校验
        std::cerr << "Failed to acquire permit." << std::endl;
        return false;
    }

    // 机器人上伺服
    if (!m_api->E_SetMot(true)) {
        checkApiError();
        return false;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 等待伺服稳定

    // 启动运动模式
    if (!m_api->E_MotionStart()) {
        checkApiError();
        return false;
    }

    std::cout << "Robot Enabled and Ready." << std::endl;
    return true;
}

bool RobotControl::disableRobot() {
    if (!m_isConnected) return false;

    // 停止运动
    m_api->E_MotionStop();
    
    // 下伺服
    m_api->E_SetMot(false);

    // 释放权限
    m_api->E_ReleasePermit(m_permit);
    
    return true;
}

bool RobotControl::moveJoint(std::vector<double> jointAngles, double speedPercent) {
    // 构造关节位置对象 E_ROB_POS (关节构造函数)
    if (jointAngles.size() < 6) return false;
    E_ROB_POS targetPos(jointAngles[0], jointAngles[1], jointAngles[2], 
                        jointAngles[3], jointAngles[4], jointAngles[5]);

    // 构造速度对象 E_ROB_SPEED
    // speedPercent: 关节速度百分比,
    // 200 TCP速度
    // 50 (对应 m_ori)：空间旋转速度
    // 20 (对应 m_exj_l)：外部轴线速度
    // 20 (对应 m_exj_r)：外部轴角速度
    E_ROB_SPEED speed(speedPercent, 200, 50, 20, 20); 

    // 构造空Zone，不进行圆滑过渡
    E_ROB_ZONE zone; 

    // 执行 MovJ2
    // IsWaitFinish = true 表示阻塞直到运动完成
    E_ROB_JOBID jobId = m_api->E_MovJ2(targetPos, speed, zone, -1, -1, -1, 
                                       E_ROB_APIBUFF(), 0.1, true);

    if (jobId.m_jobID < 0) {
        checkApiError();
        return false;
    }
    return true;
}

bool RobotControl::moveLinear(std::vector<double> targetPos, double lineSpeed) {
    if (targetPos.size() < 6) return false;

    // 构造笛卡尔空间形态配置
    // 直线运动通常需要指定形态，或者使用 E_ROB_POSCFG() 默认值
    // 指的是机器人以一个什么姿态过去，有多种解
    E_ROB_POSCFG cfg(0); // 这里的0代表形态需根据实际情况填入，或依赖控制器自动规划

    // 构造空间位置对象 (笛卡尔构造函数)
    // 参数: cfg, x, y, z, a, b, c
    E_ROB_POS targetCartPos(cfg, targetPos[0], targetPos[1], targetPos[2], 
                            targetPos[3], targetPos[4], targetPos[5]);

    // 设置直线速度
    E_ROB_SPEED speed(20, lineSpeed, 50, 20, 20); // 参数2是TCP线速度

    // 执行 MovL2
    E_ROB_JOBID jobId = m_api->E_MovL2(targetCartPos, speed, E_ROB_ZONE(), 
                                       -1, -1, -1, -1, E_ROB_APIBUFF(), 0.1, true);

    if (jobId.m_jobID < 0) {
        checkApiError();
        return false;
    }
    return true;
}

bool RobotControl::moveCircular(std::vector<double> auxPos, std::vector<double> targetPos, double lineSpeed) {
    if (auxPos.size() < 6 || targetPos.size() < 6) return false;

    E_ROB_POSCFG cfg(0);
    
    // 构造辅助点 (圆弧中间点)
    E_ROB_POS pAux(cfg, auxPos[0], auxPos[1], auxPos[2], auxPos[3], auxPos[4], auxPos[5]);
    
    // 构造目标点
    E_ROB_POS pEnd(cfg, targetPos[0], targetPos[1], targetPos[2], targetPos[3], targetPos[4], targetPos[5]);

    E_ROB_SPEED speed(20, lineSpeed, 50, 20, 20);

    // 执行 MovC2
    E_ROB_JOBID jobId = m_api->E_MovC2(pAux, pEnd, speed, E_ROB_ZONE(), 
                                       -1, -1, -1, -1, E_ROB_APIBUFF(), 0.1, true);

    if (jobId.m_jobID < 0) {
        checkApiError();
        return false;
    }
    return true;
}

std::vector<double> RobotControl::getCurrentJoints() {
    std::vector<double> joints;
    // 获取当前关节坐标
    E_ROB_POS pos = m_api->E_GetCurJPos();
    
    // 未找到文档的详细解释，E_ROB_POS解析只能通过Print试
    
    return joints;
}

bool RobotControl::checkApiError() {
    int errId = m_api->E_GetErrorId();
    if (errId != 0) {
        // 获取错误详情
        std::string errMsg = m_api->E_GetErrorString(errId); 
        std::cerr << "API Error ID: " << errId << " Msg: " << errMsg << std::endl;
        return true;
    }
    return false;
}