#include "S_FormAbout.h"
#include "ui_S_FormAbout.h"

S_FormAbout::S_FormAbout(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::S_FormAbout)
{
    ui->setupUi(this);
}

S_FormAbout::~S_FormAbout()
{
    delete ui;
}
