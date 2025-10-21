#include "petwindows.h"

PetWindows::PetWindows(QWidget *parent)
    : QWidget(parent)  // 继承QWidget的构造
{
    // -------------------------- 1. 透明窗口配置 --------------------------
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);  // 无边框+置顶
    setAttribute(Qt::WA_TranslucentBackground, true);  // 背景透明
    setAttribute(Qt::WA_ShowWithoutActivating, true);  // 不抢占焦点

    // -------------------------- 2. 加载序列帧路径 --------------------------
    m_totalFrameCount = 54;  // 00-53共54帧，需与实际图片数量一致

    for (int i = 0; i < m_totalFrameCount; ++i)
    {
        // 拼接资源路径（对应res.qrc中的索引）
        QString framePath = QString(":/res/SayHello/SayHello%1.png")
                            .arg(i, 2, 10, QChar('0'));  // 补零为两位数（如01）
        m_framePaths.append(framePath);
    }

    // -------------------------- 3. 初始化图片显示（用QLabel承载） --------------------------
    QLabel *petLabel = new QLabel(this);  // 动态创建QLabel（无需UI文件）
    petLabel->setStyleSheet("background: transparent;");  // Label透明
    petLabel->setScaledContents(true);  // 图片适应Label大小
    // 加载第一帧图片
    QPixmap firstFrame(m_framePaths[0]);

    if (!firstFrame.isNull())
    {
        petLabel->setPixmap(firstFrame);
        this->resize(firstFrame.size());  // 窗口大小适配图片
        petLabel->resize(firstFrame.size());  // Label大小适配图片
    }

    // -------------------------- 4. 启动序列帧动画 --------------------------
    m_animTimer = new QTimer(this);
    m_animTimer->setInterval(100);  // 100ms/帧（10fps），可调整速度
    m_currentFrameIndex = 0;
    // 绑定定时器槽函数
    connect(m_animTimer, &QTimer::timeout, this, &PetWindows::onTimerTimeout);
    m_animTimer->start();
}

PetWindows::~PetWindows()
{
    // 释放资源（定时器会被父窗口自动释放，此处可省略，但显式写更清晰）
    if (m_animTimer)
    {
        m_animTimer->stop();
        delete m_animTimer;
        m_animTimer = nullptr;
    }
}

// -------------------------- 5. 帧切换槽函数 --------------------------
void PetWindows::onTimerTimeout()
{
    // 循环切换帧：到最后一帧后回到0
    m_currentFrameIndex = (m_currentFrameIndex + 1) % m_totalFrameCount;
    // 加载当前帧图片
    QPixmap currentFrame(m_framePaths[m_currentFrameIndex]);

    if (!currentFrame.isNull())
    {
        // 找到动态创建的QLabel（通过objectName筛选，避免误操作）
        QLabel *petLabel = findChild<QLabel*>();  // 此处因只创建了一个QLabel，可直接获取

        if (petLabel)
        {
            petLabel->setPixmap(currentFrame);
        }
    }
}

// -------------------------- 6. 鼠标拖动功能 --------------------------
void PetWindows::mousePressEvent(QMouseEvent *event)
{
    // 左键按下时，记录鼠标相对于窗口的位置
    if (event->button() == Qt::LeftButton)
    {
        m_lastMousePos = event->globalPos() - this->frameGeometry().topLeft();
    }
}

void PetWindows::mouseMoveEvent(QMouseEvent *event)
{
    // 拖动时更新窗口位置
    if (event->buttons() & Qt::LeftButton)
    {
        this->move(event->globalPos() - m_lastMousePos);
    }
}
