#ifndef RADARVIEW_H
#define RADARVIEW_H

#include <QWidget>
#include <QPainter>
#include <QtMath>
#include <QWheelEvent> // 必须包含
#include <QPixmap>     // 必须包含
#include "struct.h"


class RadarView : public QWidget
{
    Q_OBJECT
public:
    enum Shape{Line,Rectangle,RoundRect,Ellipse,Polygon,Polyline,Points,Arc,Path,Text,Pixmap};//枚举，第一个成员默认值为0
    explicit RadarView(QWidget *parent = nullptr); // 修正构造函数名

    bool mbDrawing;//正在绘制
    bool mbDrawingTrack;
    bool mbDrawingTarget;
    bool mbDrawingPH;
    bool mbDrawingFG;
    bool mbDrawingSSTarget ;
    bool mbDrawingSSTrack;
    bool mbDrawingSSPH;
    bool mbDrawingSSFG;

    //新增20220726
    bool mbDrawingMBDD;
    bool mbDrawingSSMBDD;

    void setShape(Shape);
    void setPen(QPen);
    void setBrush(QBrush);
    void setFillRule(Qt::FillRule);
    void paintEvent(QPaintEvent *) override;
    void setPaintAreaSize(int w,int h);
    void setPaintAreaNum(unsigned int areaNum);

    void DrawRadarPView(int type); //绘制p显

    //  void mouseDoubleClickEvent(QMouseEvent *event);
    void wheelEvent(QWheelEvent *event) override;
    // void mousePressEvent(QMouseEvent *event);

    void DrawGridLine();//绘制左侧一次显示区显示外框,网格（误差）
    void DrawScaleLine(int width, int height,int plus);//绘制坐标轴,plus:y值正负
    void DrawRectArea();

    void DrawSLineView();
    void DrawRCheckView();



    QPixmap GetPixmap();
    QPixmap GetClearPixmap();
    void SetPixmap(QPixmap map);

    int wheelNum = 0;

signals:

public slots:

private:
    int circleRNum =4;
    unsigned int areaNumber = 0; // 初始化，防止逻辑判断出错
    Shape shape;
    QPen pen;
    QBrush brush;
    Qt::FillRule fillRule;
    QPixmap pix;
    QPixmap pixClear;
    QPixmap pixButton;



};
#endif //RADARVIEW_H
