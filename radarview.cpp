#include "radarview.h"
#include <QPainter>
#include <QtMath>
#include <QWheelEvent>
#include <QDebug>
#include "mainwindow.h"

// RadarView::RadarView(QWidget *parent) : QWidget(parent) {
//     setAttribute(Qt::WA_StyledBackground, true);
//     setStyleSheet("background-color: #000D00; border: 1px solid #004400;");
// }

// void RadarView::setTargets(const QVector<Target> &targets) {
//     m_targets = targets;
//     update();
// }


//#define pix_length 360

float m_zoomFactor = 1.0f;     // 显示放大倍率
QPointF m_viewOffset(0, 0);    // 视口偏移量（像素单位）

float l_scale = 8000.0;


RadarView::RadarView(QWidget *parent) : QWidget(parent)
{
    setPalette(QPalette(Qt::transparent));
    // setAutoFillBackground(true);


    this->setMouseTracking(true);
}

void RadarView::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing); //抗锯齿

    QFont font("Arial", 10);
    p.setFont(font);

    // --- 核心变换逻辑 ---
    p.translate(width() / 2 + m_viewOffset.x(), height() / 2 + m_viewOffset.y()); // 应用偏移
    p.scale(m_zoomFactor, m_zoomFactor); // 应用显示缩放
    // ------------------

    int side = qMin(width(), height());
    int radius = side / 2 - 50; // 留出 50px 给最外圈的方位标签

    // 3. 计算细分逻辑
    // 动态细分因子：缩放倍数越大，分割越细
    // 例如：1x时不细分，2x时一分为二，5x时一分为五
    int subdivision = 1;
    if (m_zoomFactor >= 2.0) subdivision = 2;
    if (m_zoomFactor >= 4.0) subdivision = 4;
    if (m_zoomFactor >= 8.0) subdivision = 8;

        int totalSteps = circleRNum * subdivision;           //总分割数
        float stepPixel = (float)radius / totalSteps;       // 每份的像素间距
        float stepValue = l_scale / totalSteps;             // 每份的物理距离
        // 4. 绘制同心圆与刻度值
        for (int i = 1; i <= totalSteps; i++)
        {
            // 当前圈的像素半径
            float currentRadius = stepPixel * i ;
            // 当前圈代表的物理距离
            float currentValue = stepValue * i ;

            // 判断是否为主刻度（整圈）
            bool isMainCircle = (i % subdivision == 0);
            bool isOutermost = (i == totalSteps);
            // 设置线条样式：主刻度实线/深色，子刻度虚线/浅色
            if (isMainCircle) {
                QPen pen(QColor(255, 255, 255, 255), 1.5, Qt::SolidLine);
                //QPen pen(QColor(0, 204, 255, 142), 1.5, Qt::SolidLine);
                pen.setCosmetic(true); // 关键：线条宽度不随缩放改变
                p.setPen(pen);
            } else {
                QPen pen(QColor(255, 255, 255, 255), 1.0, Qt::DotLine);
                //QPen pen(QColor(0, 204, 255, 200), 1.0, Qt::DotLine);
                pen.setCosmetic(true);
                p.setPen(pen);
            }
            p.drawEllipse(QPointF(0, 0), currentRadius, currentRadius);

            // 5. 绘制文字刻度（仅在上方绘制一列即可，或按需旋转）
            // 只有主刻度或者放大倍数很大时才显示所有子刻度数值，避免拥挤
            if ((isMainCircle || m_zoomFactor > 3.0) && !isOutermost) {
                for (int j = 0; j < 4; j++) {
                p.save();
                // 1. 旋转坐标系到对应的十字轴线 (0, 90, 180, 270)
                 p.rotate(90 * j);
                // 移动到文字绘制位置（圆圈上方）
                p.translate(0, -currentRadius);
                // 关键：逆向缩放，确保文字大小在屏幕上保持恒定，不随地图放大而变大
                p.scale(1.0 / m_zoomFactor, 1.0 / m_zoomFactor);

                // 绘制背景由暗色衬托，防止文字与雷达回波重叠（可选）
                // p.setPen(Qt::black); ...

                p.setPen(QColor(255,255,255,255));
                // 调整文字位置微调 (y轴向上偏移)
                p.drawText(QRectF(-30, -15, 60, 15), Qt::AlignCenter, QString::number(currentValue, 'f', 0));
                p.restore();
                }
            }
        }

    //刻度指针与方位标签
   // p.setPen(QPen(QColor(0,204,255,200),1.5,Qt::SolidLine));
    p.setPen(QPen(QColor(255,255,255,255),1.5,Qt::SolidLine));
    for (int i = 0; i<12; i++)
    {
        p.save(); // 1. 保存当前坐标状态

        // 计算当前角度 (30, 60, ... 360)
        int angle = (i + 1) * 30;

        // 2. 旋转坐标系指向当前角度
        p.rotate(angle);

        // 3. 移动到圆周边缘 (radius 是逻辑坐标，会随 zoom 变大)
        p.translate(0, -radius);

        // 4. 【核心】逆向缩放：抵消全局 m_zoomFactor，回归屏幕像素尺度
        // 执行这步后，绘图单位变为实际屏幕像素
        p.scale(1.0 / m_zoomFactor, 1.0 / m_zoomFactor);

        // 5. 设置文字偏移 (25px)
        // 放在 scale 之后，表示永远距离圆圈 25 个屏幕像素，不会因为放大而变远
        p.translate(0, -15);

        // 6. 【可选】反向旋转：让文字保持“水平直立”
        p.rotate(-angle);

        // 7. 绘制文字
        QString text = (angle == 360) ? "0°" : QString::number(angle) + "°";
        p.drawText(QRectF(-30, -10, 60, 20), Qt::AlignCenter, text);

        p.restore(); // 8. 恢复状态，准备画下一个
    }


    for(int i = 0; i<36; i++)
    {
        p.rotate(10);
        p.drawLine(QPoint(0,radius-5), QPoint(0,radius));
    }

    //p.setPen(QPen(QColor(0,204,255,200),0.2,Qt::SolidLine));
    p.setPen(QPen(QColor(255,255,255,255),0.2,Qt::SolidLine));

    for(int j = 0; j<6; j++)
    {
        p.rotate(30);
        p.drawLine(QPoint(0,radius),QPoint(0,-radius));
    }

}

void RadarView::wheelEvent(QWheelEvent *event)
{
    // 1. 保持 l_scale 物理量程不变
    // 2. 计算缩放倍率
    float step = (event->angleDelta().y() > 0) ? 1.1f : 0.9f;
    float newZoom = m_zoomFactor * step;

    // 限制缩放范围：1倍（全览）到 10倍（局部精细）
    if (newZoom >= 1.0f && newZoom <= 10.0f) {
        // 3. 实现以鼠标为中心的缩放偏移计算
        QPointF mousePos = event->position();
        QPointF center(width() / 2.0, height() / 2.0);

        // 计算鼠标相对于当前中心点的偏移
        m_viewOffset = (m_viewOffset - (mousePos - center)) * step + (mousePos - center);

        m_zoomFactor = newZoom;
    } else if (newZoom < 1.0f) {
        // 重置为原始视口
        m_zoomFactor = 1.0f;
        m_viewOffset = QPointF(0, 0);
    }

    this->update();
}





