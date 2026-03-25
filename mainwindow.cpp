#include "appconfig.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "radarcommunicationmodule.h"
#include "parametersetdlg.h"
#include "polarscanwidget.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // read saved parameters so the view is initialized correctly
    AppConfig::readConfig();

    resize(1600, 900); // 16:9 宽屏布局

    InitTargetTable();
    InitRadar();
    InitBScan();
    InitPScan();

    // apply the configured B scan ranges immediately
    DrawRangeLine(0, 0);


}
MainWindow::~MainWindow() {
    // 释放由 uic 自动生成的 UI 类实例

    // 该操作会触发 ui 内部所有通过 setupUi 生成的控件的销毁过程
    delete ui;
}


void MainWindow::InitTargetTable()
{
    // 设置列表表头
    ui->mbtrackList->setRowCount(30);
    ui->mbtrackList->setColumnCount(4);
    ui->mbtrackList->setHorizontalHeaderLabels({"编号", "方位(°)", "距离(km)","目标类型"});
    ui->mbtrackList->verticalHeader()->setDefaultSectionSize(20);//设置行高
    ui->mbtrackList->setMinimumHeight(20);
}

void MainWindow::InitRadar()
{
    qDebug() << "MainWindow::InitRadar()";
    // QString ip = AppConfig::UdpBindIP;
    // quint16 port = AppConfig::UdpBindPort;
    QString ip;
    quint16 port;

    if(pRadarCommunicationModule_ == nullptr){
        pRadarCommunicationModule_ = new RadarCommunicationModule(nullptr, ip, port);
        pRadarCommunicationModule_->moveToThread(&radarThread_);
        connect(&radarThread_,&QThread::started, pRadarCommunicationModule_ , &RadarCommunicationModule::slotStart);
        connect(&radarThread_,&QThread::finished, pRadarCommunicationModule_ , &RadarCommunicationModule::deleteLater);

        // connect(this,&MainWindow::sigSendDatas, pRadarCommunicationModule_ , &RadarCommunicationModule::slotSendDatas);

        //sigRawDatas
        // connect(pRadarCommunicationModule_,&RadarCommunicationModule::sigRawDatas,
        //         this , &MainWindow::slotRawDatas);
    }

    // if(pSendDatasModule_ == nullptr){
    //     pSendDatasModule_ = new SendDatasModule();
    //     pSendDatasModule_->moveToThread(&sendDatasThread_);
    //     // connect(&sendDatasThread_,&QThread::started, pSendDatasModule_ , &SendDatasModule::slotStart);
    //     connect(&sendDatasThread_,&QThread::finished, pSendDatasModule_ , &SendDatasModule::deleteLater);

    //     connect(this,&MainWindow::sigSendDatas, pSendDatasModule_ , &SendDatasModule::slotSendDatas);
    // }
    // if(pDataprocess_ == nullptr){
    //     pDataprocess_  = new Dataprocess();
    //     pDataprocess_->moveToThread(&dataprocessThread_);
    //     connect(&dataprocessThread_,&QThread::started,  pDataprocess_ , &Dataprocess::slotStart);
    //     connect(&dataprocessThread_,&QThread::finished, pDataprocess_ , &Dataprocess::deleteLater);

    //     connect(pDataprocess_, &Dataprocess::sigSearchtrack,     this, &MainWindow::slotSearchtrack);
    //     connect(pDataprocess_, &Dataprocess::sigSearchOnce,      this, &MainWindow::slotSearchOnce);

    //     connect(pDataprocess_, &Dataprocess::sigMsg,      this, &MainWindow::showMsg);

    //     connect(pDataprocess_, &Dataprocess::sigPhase, this, &MainWindow::slotPhase);

    //     connect(pDataprocess_, &Dataprocess::sigPhase, this, &MainWindow::slotSystemTest);

    //     connect(pDataprocess_, &Dataprocess::sigRadarWorkStat, this, &MainWindow::slotRadarWorkStat);
    // }
    //开启线程
    radarThread_.start();
    // sendDatasThread_.start();
    // dataprocessThread_.start();
}


void MainWindow::on_ViewChangeBtn_clicked()
{
    // 1. 获取当前索引
    int currentIdx = ui->stackedWidget->currentIndex();
    // 2. 计算目标索引 (假设只有两页：0 和 1)
    int targetIdx = 1 - currentIdx;
    // 3. 执行切换
    ui->stackedWidget->setCurrentIndex(targetIdx);

}

void MainWindow::InitBScan()
{
    ui->customPlotB->setInteraction(QCP::iRangeDrag, false); // 关闭拖动
    ui->customPlotB->setInteractions(QCP::iSelectItems  | QCP::iSelectPlottables);
    // ui->customPlotB->setSelectionRectMode(QCP::srmSelect);             // 鼠标框选
    // ui->customPlotB->setMultiSelectModifier(Qt::ControlModifier);     // 使用ctrl键来多选
    ui->customPlotB->xAxis->setRange(0, 360);
    ui->customPlotB->yAxis->setRange(0, 5000);

    ui->customPlotB->axisRect()->setRangeZoomFactor(0.5, 0.8);
    ui->customPlotB->axisRect()->setupFullAxesBox();

    // connect(ui->customPlotB->xAxis,SIGNAL(rangeChanged(QCPRange)),this,SLOT(setxAxisRangeB(QCPRange)));
    // connect(ui->customPlotB->yAxis,SIGNAL(rangeChanged(QCPRange)),this,SLOT(setyAxisRangeB(QCPRange)));


    ui->customPlotB->xAxis->setVisible(true);
    ui->customPlotB->xAxis2->setVisible(true);
    ui->customPlotB->yAxis->setVisible(true);
    ui->customPlotB->yAxis2->setVisible(true);
    ui->customPlotB->yAxis->setLabel(tr("距离(M)"));
    ui->customPlotB->xAxis->setLabel(tr("方位(°)"));

    ui->customPlotB->xAxis2->setTickLabels(true);
    ui->customPlotB->yAxis2->setTickLabels(true);

    //    ui->customPlot->axisRect()->setBackground(QBrush(Qt::darkGreen));//背景色
    //    ui->customPlotB->axisRect()->setBackground(QBrush(Qt::cyan));//背景色

    connect(ui->customPlotB->xAxis, SIGNAL(rangeChanged(QCPRange)), ui->customPlotB->xAxis2, SLOT(setRange(QCPRange)));
    connect(ui->customPlotB->yAxis, SIGNAL(rangeChanged(QCPRange)), ui->customPlotB->yAxis2, SLOT(setRange(QCPRange)));


    //        QCPGraph *graph = ui->customPlot->addGraph();
    //        ui->customPlot->graph()->setPen(QPen(Qt::blue, 20));


    ui->customPlotB->setContextMenuPolicy (Qt::CustomContextMenu);//右键菜单策略
    connect(ui->customPlotB, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(slotPPIShowMenuB(const QPoint &)));//自定义右键菜单策略被触发

    // connect(ui->customPlotB, &QCustomPlot::selectionChangedByUser, this, &MainWindow::selectionChangedB);



    QBrush whiteBrush(Qt::darkGray);

    ui->customPlotB->setBackground(whiteBrush);
    ui->customPlotB->axisRect()->setBackground(whiteBrush);
    // ui->customPlotB->axisRect()->setMinimumMargins(QMargins(0, 0, 0, 0));
    // ui->customPlot->axisRect()->setMargins(QMargins(0, 0, 0, 0));
    ui->customPlotB->xAxis->setLabelColor(Qt::white);
    ui->customPlotB->yAxis->setLabelColor(Qt::white);
    ui->customPlotB->xAxis->setTickLabelColor(Qt::white);
    ui->customPlotB->yAxis->setTickLabelColor(Qt::white);
    ui->customPlotB->xAxis2->setLabelColor(Qt::white);
    ui->customPlotB->yAxis2->setLabelColor(Qt::white);
    ui->customPlotB->xAxis2->setTickLabelColor(Qt::white);
    ui->customPlotB->yAxis2->setTickLabelColor(Qt::white);


    // 3. 设置交互模式
    // ui->customPlotB->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectAxes);
    ui->customPlotB->setSelectionRectMode(QCP::srmZoom);//选择矩形框模式为缩放模式

    // 4. 设置选择矩形样式
    ui->customPlotB->selectionRect()->setPen(QPen(Qt::blue, 1, Qt::DashLine));
    ui->customPlotB->selectionRect()->setBrush(QBrush(QColor(0, 0, 255, 50)));

    // 5. 连接信号槽实现右键恢复原始视图
    // connect(ui->customPlotB, &QCustomPlot::mousePress, [=](QMouseEvent *event) {
    //     if (event->button() == Qt::RightButton) {
    //         this->UpdateConfig();
    //     }
    // });

    // ui->customPlotB->setSelectionRectMode(QCP::srmCustom);
    // connect(ui->customPlotB, &QCustomPlot::processRectSelection, [=](QRect rect, QMouseEvent *event) {
    //     if (event->type() == QEvent::MouseButtonRelease) {
    //         QCPRange xRange(rect.left(), rect.right());
    //         QCPRange yRange(rect.top(), rect.bottom());
    //         ui->customPlotB->xAxis->setRange(xRange);
    //         ui->customPlotB->yAxis->setRange(yRange);
    //         ui->customPlotB->replot();
    //     }
    // });

    // ui->customPlotB->setSelectionRectMode(QCP::srmCustom);
    // ui->customPlotB->selectionRect()->setPen(QPen(Qt::black, 1, Qt::DashLine)); // 虚线边框
    // ui->customPlotB->selectionRect()->setBrush(QBrush(QColor(0,0,100,50)));    // 半透明蓝色填充

    // QCPSelectionRect *selectionRect = new QCPSelectionRect(ui->customPlotB);
    // connect(selectionRect, &QCPSelectionRect::accepted, [=]() {
    //     // 当选择完成时，获取矩形范围并放大
    //     QRectF rect = selectionRect->rect(); // 获取选择的矩形区域（像素坐标）

    //     // 转换为坐标轴范围
    //     double x1 = ui->customPlotB->xAxis->pixelToCoord(rect.left());
    //     double x2 = ui->customPlotB->xAxis->pixelToCoord(rect.right());
    //     double y1 = ui->customPlotB->yAxis->pixelToCoord(rect.top());
    //     double y2 = ui->customPlotB->yAxis->pixelToCoord(rect.bottom());

    //     // 设置新的坐标轴范围
    //     ui->customPlotB->xAxis->setRange(x1, x2);
    //     ui->customPlotB->yAxis->setRange(y1, y2);
    //     ui->customPlotB->replot();
    // });

    // 在绘图前调用
    ui->customPlotB->setNotAntialiasedElements(QCP::aeAll);
    ui->customPlotB->setNoAntialiasingOnDrag(true);
#if 0
    // 设置自定义选择矩形模式
    ui->customPlotB->setSelectionRectMode(QCP::srmCustom);

    // 连接信号QCPSelectionRect
    connect(ui->customPlotB->selectionRect(), &QCPSelectionRect::accepted,
            [=](const QRect &rect, QMouseEvent *event) {
                if (event->type() == QEvent::MouseButtonRelease) {
                    // 将视图坐标转换为轴坐标
                    QCPRange xRange = ui->customPlotB->xAxis->range();
                    QCPRange yRange = ui->customPlotB->yAxis->range();

                    double x1 = ui->customPlotB->xAxis->pixelToCoord(rect.left());
                    double x2 = ui->customPlotB->xAxis->pixelToCoord(rect.right());
                    double y1 = ui->customPlotB->yAxis->pixelToCoord(rect.top());
                    double y2 = ui->customPlotB->yAxis->pixelToCoord(rect.bottom());

                    qDebug() << "Selected area (data coords):"
                             << QRectF(x1, y1, x2-x1, y2-y1);

                    if(x2-x1 > 0){
                        double factor = 1.5;
                        // X轴
                        QCPRange xRange = ui->customPlotB->xAxis->range();
                        double xCenter = xRange.center();
                        double xNewSize = xRange.size() / factor;

                        double xLeft  = xCenter - xNewSize/2;
                        double xRight = xCenter + xNewSize/2;
                        if(xLeft < 0){
                            xLeft = 0;
                        }
                        if(xRight > 360){
                            xRight = 360;
                        }
                        ui->customPlotB->xAxis->setRange(xLeft, xRight);


                        // Y轴
                        QCPRange yRange = ui->customPlotB->yAxis->range();
                        double yCenter = yRange.center();
                        double yNewSize = yRange.size() / factor;

                        double yUp     = yCenter + yNewSize/2;
                        double yBottom = yCenter - yNewSize/2;

                        if(yBottom < 0){
                            yBottom = 0;
                        }
                        if(yUp > AppConfig::B_dis_stop){
                            yUp = AppConfig::B_dis_stop;
                        }
                        ui->customPlotB->yAxis->setRange(yBottom, yUp);

                        ui->customPlotB->replot();
                    }else{
                        double factor = 0.5;
                        // X轴
                        QCPRange xRange = ui->customPlotB->xAxis->range();
                        double xCenter = xRange.center();
                        double xNewSize = xRange.size() / factor;

                        double xLeft  = xCenter - xNewSize/2;
                        double xRight = xCenter + xNewSize/2;
                        if(xLeft < 0){
                            xLeft = 0;
                        }
                        if(xRight > 360){
                            xRight = 360;
                        }
                        ui->customPlotB->xAxis->setRange(xLeft, xRight);
                        // Y轴
                        QCPRange yRange = ui->customPlotB->yAxis->range();
                        double yCenter = yRange.center();
                        double yNewSize = yRange.size() / factor;
                        ui->customPlotB->yAxis->setRange(yCenter - yNewSize/2, yCenter + yNewSize/2);

                        double yUp     = yCenter + yNewSize/2;
                        double yBottom = yCenter - yNewSize/2;

                        if(yBottom < 0){
                            yBottom = 0;
                        }
                        if(yUp > AppConfig::B_dis_stop){
                            yUp = AppConfig::B_dis_stop;
                        }
                        ui->customPlotB->yAxis->setRange(yBottom, yUp);

                        ui->customPlotB->replot();
                    }
                }
            });
#endif
}
void MainWindow::UpdateConfig()
{

    DrawRangeLine(1, 1);
}
void MainWindow::slotPPIShowMenuB(const QPoint &pos)
{
    //设置菜单选项
    QMenu *menu = new QMenu(ui->customPlotB);
    menu->setAttribute(Qt::WA_DeleteOnClose);

    // if (selectedID_ != static_cast<unsigned long int>(0)){
    //     // QAction *pDelOne = new QAction(tr("清除该航迹 [%1]").arg(selectedID_), ui->customPlotB);
    //     // QAction *pStra = new QAction("清除该航迹",ui->customPlotB);
    //     QAction *pStra = new QAction(tr("清除该航迹 [%1]").arg(selectedID_),ui->customPlotB);
    //     connect (pStra,&QAction::triggered,[this](){
    //         if (pSelectedLableB_) {                       // 如果当前有显示
    //             ui->customPlotB->removeItem(pSelectedLableB_); // 从图层移除
    //             // delete pSelectedLableB_;                     // 立即释放对象
    //             // pSelectedLableB_ = nullptr;               // 指针置空，防止野指针
    //         }
    //         if(uav_collection_.contains(selectedID_)){
    //             uav_collection_.remove(selectedID_);
    //         }
    //         sendTrackDelete(selectedID_);
    //         selectedID_ = 0;
    //         ui->customPlotB->replot();
    //     });
    //     menu->addAction(pStra);
    // }

    // QAction *pnew = new QAction(tr("清除航迹"),ui->customPlotB);
    // connect (pnew,&QAction::triggered,[this](){
    //     // clearPointsB();
    //     clearSelectedLabelB();
    //     clearTracksB();
    //     uav_collection_.clear();
    //     selectedID_ = 0;
    // });
    // menu->addAction(pnew);

    // QAction *pOnce = new QAction("清除一次点",ui->customPlotB);
    // connect (pOnce,&QAction::triggered,[this](){
    //     // clearSelectedOnceLabel();
    //     for(int i=0; i<360; i++){
    //         dots_collection_[i].clear();
    //     }
    //     clearOnce();
    // });
    // menu->addAction(pOnce);

    QAction *pRestore  = new QAction("恢复",ui->customPlotB);
    connect (pRestore,&QAction::triggered,[this](){
        UpdateConfig();
    });
    menu->addAction(pRestore);
    menu->popup(ui->customPlotB->mapToGlobal(pos));
}

void MainWindow::DrawRangeLine(int num, float r)
{
    //int n = AppConfig::PRadius / AppConfig::Concentric_circle_spacing;

    // ui->customPlotB->xAxis->setRange(0, 360);
    // ui->customPlotB->yAxis->setRange(0, AppConfig::PRadius);

    // ui->customPlotB->xAxis->setRangeLower(0);
    // ui->customPlotB->xAxis->setRangeUpper(360);
    // ui->customPlotB->yAxis->setRangeLower(0);
    // ui->customPlotB->yAxis->setRangeUpper(5000);

    ui->customPlotB->xAxis->setRangeLower(AppConfig::B_AZ_start);
    ui->customPlotB->xAxis->setRangeUpper(AppConfig::B_AZ_stop);
    ui->customPlotB->yAxis->setRangeLower(AppConfig::B_dis_start);
    ui->customPlotB->yAxis->setRangeUpper(AppConfig::B_dis_stop);

    QPen zeroLinePen(Qt::red);
    zeroLinePen.setWidth(1.0);
    zeroLinePen.setStyle(Qt::SolidLine);

    // 设置x轴网格线的零线属性
    ui->customPlotB->xAxis->grid()->setZeroLinePen(zeroLinePen);


    ui->customPlotB->replot();

}

void MainWindow::InitPScan()
{
    // Create and setup polar scan widget
    pPolarScanWidget = new PolarScanWidget(nullptr);
    pPolarScanWidget->setMaxDistance(5000.0);

    // Replace the customPlotP in stackedWidget with PolarScanWidget
    // Remove old customPlotP widget
    if (ui->stackedWidget->widget(1) == ui->customPlotP) {
        ui->stackedWidget->removeWidget(ui->customPlotP);
        ui->customPlotP->hide();
    }

    // Add the new PolarScanWidget at index 1
    ui->stackedWidget->insertWidget(1, pPolarScanWidget);
}


void MainWindow::DrawPolarGrid()
{
    // Polar grid drawing is now handled by PolarScanWidget
    // This function is kept for compatibility but does nothing
}


void MainWindow::slotPPIShowMenuP(const QPoint &pos)
{
    // Right-click menu is now handled by PolarScanWidget
    // This function is kept for compatibility but does nothing
}



void MainWindow::on_configBtn_clicked()
{
    // open the parameter set dialog and update configuration
    parameterSetDlg dlg(this);
    // dialog will use default values (all 0) from constructor
    // connect to receive updates
    connect(&dlg, &parameterSetDlg::bRangeUpdated, this, [this](int start, int stop){
        // update config already done in dialog; just refresh the view
        Q_UNUSED(stop);
        DrawRangeLine(0, 0);
    });
    connect(&dlg, &parameterSetDlg::azRangeUpdated, this, [this](int azStart, int azStop){
        Q_UNUSED(azStart);
        Q_UNUSED(azStop);
        DrawRangeLine(0, 0);
    });
    dlg.exec();
}

// void MainWindow::on_workmodeBtn_clicked()

// {

// }
