#include "parametersetdlg.h"
#include "ui_parametersetdialog.h"
#include "appconfig.h"
#include <QPushButton>

parameterSetDlg::parameterSetDlg(QWidget *parent)
    : QDialog(parent), ui(new Ui::parametersetDialog)
{
    ui->setupUi(this);

    // configure spinbox ranges and defaults
    ui->spinBox->setRange(0, 50000);        // distance start
    ui->spinBox_2->setRange(0, 50000);      // distance stop
    ui->spinBox_3->setRange(-360, 360);     // azimuth start
    ui->spinBox_4->setRange(-360, 360);     // azimuth stop

    // default values: all spinboxes set to 0
    ui->spinBox->setValue(0);
    ui->spinBox_2->setValue(0);
    ui->spinBox_3->setValue(0);
    ui->spinBox_4->setValue(0);

    // connect button signals if not handled by auto-connect
    connect(ui->okBtn, &QPushButton::clicked, this, &parameterSetDlg::on_okBtn_clicked);
    connect(ui->applyBtn, &QPushButton::clicked, this, &parameterSetDlg::on_applyBtn_clicked);
    connect(ui->cancleBtn, &QPushButton::clicked, this, &parameterSetDlg::on_cancleBtn_clicked);
}

parameterSetDlg::~parameterSetDlg()
{
    delete ui;
}

void parameterSetDlg::setBValues(int disStart, int disStop, int azStart, int azStop)
{
    ui->spinBox->setValue(disStart);
    ui->spinBox_2->setValue(disStop);
    ui->spinBox_3->setValue(azStart);
    ui->spinBox_4->setValue(azStop);
}

void parameterSetDlg::on_okBtn_clicked()
{
    // apply and close dialog
    on_applyBtn_clicked();
    accept();
}

void parameterSetDlg::on_applyBtn_clicked()
{
    int disStart = ui->spinBox->value();
    int disStop  = ui->spinBox_2->value();
    int azStart  = ui->spinBox_3->value();
    int azStop   = ui->spinBox_4->value();

    // update global configuration
    AppConfig::B_dis_start = disStart;
    AppConfig::B_dis_stop  = disStop;
    AppConfig::B_AZ_start  = azStart;
    AppConfig::B_AZ_stop   = azStop;

    // do not write configuration to disk; B-range should reset on next launch
    // AppConfig::writeConfig();

    emit bRangeUpdated(disStart, disStop);
    emit azRangeUpdated(azStart, azStop);
}

void parameterSetDlg::on_cancleBtn_clicked()
{
    reject();
}
