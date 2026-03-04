#ifndef PARAMETERSETDLG_H
#define PARAMETERSETDLG_H

#include <QDialog>

namespace Ui {
class parametersetDialog;
}

class parameterSetDlg : public QDialog
{
    Q_OBJECT
public:
    explicit parameterSetDlg(QWidget *parent = nullptr);
    ~parameterSetDlg();

    /// initialize dialog controls with current configuration values
    void setBValues(int disStart, int disStop, int azStart, int azStop);

signals:
    /// emitted when the B range values are changed (on apply/ok)
    void bRangeUpdated(int disStart, int disStop);
    /// optional azimuth range update signal
    void azRangeUpdated(int azStart, int azStop);

private slots:
    void on_okBtn_clicked();
    void on_applyBtn_clicked();
    void on_cancleBtn_clicked();

private:
    Ui::parametersetDialog *ui;

};

#endif // PARAMETERSETDLG_H
