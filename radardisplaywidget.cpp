#include "radardisplaywidget.h"

RadarDisplayWidget::RadarDisplayWidget(QWidget *parent)
    : QWidget{parent},
    m_currentMode(Mode_BScope)
{

    initBScope();
    initPScope();

    m_stackedLayout->addWidget(m_bScopePlot);
    m_stackedLayout->addWidget(m_pScopePlot);

    m_stackedLayout->setCurrentIndex(m_currentMode);
}

void RadarDisplayWidget::initBScope()
{
    // B显初始化：直角坐标系，通常使用 QCPColorMap 绘制方位-距离图
    m_bScopePlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    m_bScopePlot->xAxis->setLabel("Azimuth (deg)");
    m_bScopePlot->yAxis->setLabel("Range (km)");

    // 理论上此处应实例化 QCPColorMap 并绑定至 xAxis 和 yAxis
    // QCPColorMap *colorMap = new QCPColorMap(m_bScopePlot->xAxis, m_bScopePlot->yAxis);
}

void RadarDisplayWidget::initPScope()
{
    // P显初始化：极坐标系
    // 注意：前提是 QCustomPlot 版本 >= 2.1 且开启了极坐标支持
    m_pScopePlot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    m_pScopePlot->plotLayout()->clear();

    // 理论上的极坐标配置逻辑（需依赖 qcustomplot 极坐标模块）
    // QCPPolarAxisRect *polarAxisRect = new QCPPolarAxisRect(m_pScopePlot);
    // m_pScopePlot->plotLayout()->addElement(0, 0, polarAxisRect);
    // polarAxisRect->angleAxis()->setRange(0, 360);
    // polarAxisRect->radiusAxis()->setRange(0, 100);
}

void RadarDisplayWidget::switchDisplayMode(DisplayMode mode)
{
    if (m_currentMode == mode) return;

    m_currentMode = mode;
    m_stackedLayout->setCurrentIndex(m_currentMode);
}

void RadarDisplayWidget::toggleDisplayMode()
{
    if (m_currentMode == Mode_BScope) {
        switchDisplayMode(Mode_PScope);
    } else {
        switchDisplayMode(Mode_BScope);
    }
}
