#include "S_FormAboutSquish.h"
#include "ui_S_FormAboutSquish.h"

S_FormAboutSquish::S_FormAboutSquish(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::S_FormAboutSquish)
{
    ui->setupUi(this);
}

S_FormAboutSquish::~S_FormAboutSquish()
{
    delete ui;
}
