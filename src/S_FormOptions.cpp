#include "S_FormOptions.h"
#include "ui_S_FormOptions.h"

#include "S_FormMain.h"

S_FormOptions::S_FormOptions(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::S_FormOptions)
{
    ui->setupUi(this);

    S_FormMain* formMain = (S_FormMain*)parent;
    ui->passCompletelyTransparentTilesCheckBox->setChecked(formMain->getPassCompletelyTransparentTiles());
    ui->passBrokenTilesCheckBox->setChecked(formMain->getPassBrokenTiles());
    ui->singleDestinationImageCheckBox->setChecked(formMain->getSingleDestinationImage());
    ui->verticalMirrorSourceTilesCheckBox->setChecked(formMain->getVerticalMirrorSourceTiles());

    m_imageMaxSizeMultiplicity = formMain->getImageMaxSizeMultiplicity();
    showImageMaxSize();
}

S_FormOptions::~S_FormOptions()
{
    delete ui;
}

void S_FormOptions::accept()
{
    S_FormMain* formMain = (S_FormMain*)parent();
    formMain->setPassCompletelyTransparentTiles(ui->passCompletelyTransparentTilesCheckBox->isChecked());
    formMain->setPassBrokenTiles(ui->passBrokenTilesCheckBox->isChecked());
    formMain->setSingleDestinationImage(ui->singleDestinationImageCheckBox->isChecked());
    formMain->setVerticalMirrorSourceTiles(ui->verticalMirrorSourceTilesCheckBox->isChecked());

    formMain->setImageMaxSizeMultiplicity(m_imageMaxSizeMultiplicity);

    QDialog::accept();
}

void S_FormOptions::on_imageMaxSizeMultiplicityMinusToolButton_clicked()
{
    if(m_imageMaxSizeMultiplicity > 0)
    {
        m_imageMaxSizeMultiplicity--;
        showImageMaxSize();
    }
}

void S_FormOptions::on_imageMaxSizeMultiplicityPlusToolButton_clicked()
{
    if(m_imageMaxSizeMultiplicity < 22)
    {
        m_imageMaxSizeMultiplicity++;
        showImageMaxSize();
    }
}

void S_FormOptions::showImageMaxSize()
{
    int imageMaxSize = (256 << m_imageMaxSizeMultiplicity);
    ui->imageMaxSizeMultiplicityLabel->setText(QString::number(imageMaxSize) + "x" + QString::number(imageMaxSize));
}
