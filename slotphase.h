#ifndef SLOTPHASE_H
#define SLOTPHASE_H

#include <QDialog>

namespace Ui {
class slotphase;
}

class slotphase : public QDialog
{
    Q_OBJECT

public:
    explicit slotphase(QWidget *parent = nullptr);
    ~slotphase();

private:
    Ui::slotphase *ui;
};

#endif // SLOTPHASE_H
