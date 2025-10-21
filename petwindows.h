#ifndef PETWINDOWS_H
#define PETWINDOWS_H
#include <QWidget>   // 新增：继承QWidget
#include <QTimer>    // 定时器：控制帧切换
#include <QList>     // 存储帧路径
#include <QPixmap>   // 加载图片
#include <QMouseEvent> // 鼠标事件：实现拖动
#include <QLabel>

class PetWindows : public QWidget  // 关键：继承QWidget才能成为窗口
{
    Q_OBJECT  // 新增：支持信号槽（定时器需用）

public:
    PetWindows(QWidget *parent = nullptr);  // 父窗口设为nullptr，独立运行
    ~PetWindows();  // 新增：释放资源

private slots:
    void onTimerTimeout();  // 定时器槽函数：切换帧

protected:
    // 鼠标事件：实现窗口拖动
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    QTimer* m_animTimer;       // 动画定时器
    QList<QString> m_framePaths;// 所有序列帧路径
    int m_currentFrameIndex;    // 当前帧索引
    int m_totalFrameCount;      // 总帧数（00-53共54帧）
    QPoint m_lastMousePos;      // 鼠标位置：用于拖动
};

#endif // PETWINDOWS_H
