#ifndef RADARDISPLAYWIDGET_H
#define RADARDISPLAYWIDGET_H

#include "qcustomplot.h"
#include <QWidget>

class RadarDisplayWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RadarDisplayWidget(QWidget *parent = nullptr);
    ~RadarDisplayWidget() override = default;

    enum DisplayMode {
        Mode_BScope = 0,
        Mode_PScope = 1
    };
    void switchDisplayMode(DisplayMode mode);
    void toggleDisplayMode();

    void initBScope();
    void initPScope();

private:
    QStackedLayout *m_stackedLayout;
    QCustomPlot *m_bScopePlot;
    QCustomPlot *m_pScopePlot;
    DisplayMode m_currentMode;
};

#endif // RADARDISPLAYWIDGET_H
