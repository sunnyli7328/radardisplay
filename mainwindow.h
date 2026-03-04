#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QThread>
#include "struct.h"

#include "pscopewidget.h"
#include "radarcommunicationmodule.h"
#include "radardisplaywidget.h"
#include "polarscanwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


    void       registerType();//注册结构体
    void       read_ini();//读取参数文件
    void       InitRadar();
    void       InitTargetTable();//创建表格
    void       InitBScan();
    void       InitPScan();  // Initialize P-scan (PPI) display


    // BScopeWidget                        *bScopeWidget;//B显绘画widget
    // PScopeWidget                        *pScopeWidget;//P显绘画widget
private:
    void DrawRangeLine(int num, float r);
    void DrawPolarGrid();  // Draw concentric circles and azimuth lines for P-scan

public slots:

    void UpdateConfig();

    void slotPPIShowMenuB(const QPoint &pos);
    void slotPPIShowMenuP(const QPoint &pos);  // Right-click menu for P-scan

private slots:


    // void on_ViewChangeBtn_clicked();

    void on_ViewChangeBtn_clicked();



    void on_configBtn_clicked();

private:
    Ui::MainWindow *ui;
    void setupMockData();

    QThread                     radarThread_;
    RadarCommunicationModule*   pRadarCommunicationModule_ = nullptr;
    PolarScanWidget*            pPolarScanWidget = nullptr;

};
#endif // MAINWINDOW_H
