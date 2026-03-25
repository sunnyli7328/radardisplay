#include "slotphase.h"
#include "ui_slotphase.h"

slotphase::slotphase(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::slotphase)
{
    ui->setupUi(this);
}

slotphase::~slotphase()
{
    delete ui;
}
