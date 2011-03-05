#include "stroma.h"
#include "ui_stroma.h"

Stroma::Stroma(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Stroma)
{
    ui->setupUi(this);
}

Stroma::~Stroma()
{
    delete ui;
}
