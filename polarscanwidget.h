#ifndef POLARSCANWIDGET_H
#define POLARSCANWIDGET_H

#include <QWidget>
#include <QVector>
#include <QPainter>

class PolarScanWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PolarScanWidget(QWidget *parent = nullptr);

    // Set the maximum distance range
    void setMaxDistance(double maxDist);

    // Set zoom level
    void setZoom(double zoomFactor);

    // Reset to default view
    void resetView();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void drawGrid(QPainter &painter);
    void drawPolarGrid(QPainter &painter);

    double m_maxDistance;
    double m_zoomFactor;
    double m_centerX;
    double m_centerY;
    double m_radius;

    QPoint m_dragStart;
    QPoint m_dragEnd;
    bool m_isDragging;
    int circleRNum =4;
};

#endif // POLARSCANWIDGET_H
