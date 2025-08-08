#include "S_FormOptions.h"
#include "ui_S_FormOptions.h"

#include "S_FormMain.h"
#include <QFileDialog>
#include "S_SignalMapperObject.h"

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

    ui->drawDebugLabelsCheckBox->setChecked(formMain->getDrawDebugLabels());
    ui->excludeTilesListFileLineEdit->setText(formMain->getExcludeTilesListFile());

    ui->resampleDestinationFilesCheckBox->setChecked(formMain->getResampleDestinationFiles());

    S_Util::ResampleVersion resampleVersion = formMain->getResampleVersion();
    switch (resampleVersion) {
    case S_Util::ResampleVersion_RTM:
        ui->resampleVersionRTMRadioButton->setChecked(true);
        break;
    case S_Util::ResampleVersion_SP1A:
        ui->resampleVersionSP1ARadioButton->setChecked(true);
        break;
    case S_Util::ResampleVersion_Xpack:
        ui->resampleVersionXpackRadioButton->setChecked(true);
        break;
    default:
        break;
    }

    // Seasons - months
    // Header
    headerMonth = new QLabel(this);
    ui->seasonsMonthsLayout->addWidget(headerMonth, 0, 0, 2, 1);

    headerSeason = new QLabel(this);
    ui->seasonsMonthsLayout->addWidget(headerSeason, 0, 1, 1, S_Util::SeasonsMap.count(), Qt::AlignHCenter);

    QLabel* header;

    int column = 1;
    foreach(S_Util::SeasonVariation seasonKey, S_Util::SeasonsMap.keys())
    {
        header = new QLabel(this);
        headerSeasonsMap.insert(seasonKey, header);
        ui->seasonsMonthsLayout->addWidget(header, 1, column, Qt::AlignHCenter);

        column++;
    }

    // Rows
    int row = 2;
    m_signalMapper = new QSignalMapper(this);
    foreach(int monthKey, S_Util::MonthsMap.keys())
    {
        const QString& monthName = S_Util::MonthsMap[monthKey];

        header = new QLabel(this);
        headerMonthsMap.insert(monthKey, header);
        ui->seasonsMonthsLayout->addWidget(header, row, 0);

        column = 1;

        foreach(S_Util::SeasonVariation seasonKey, S_Util::SeasonsMap.keys())
        {
            QCheckBox* checkBox = new QCheckBox(this);

            connect(checkBox, SIGNAL(clicked()), m_signalMapper, SLOT(map()));
            S_SignalMapperObject* signalMapperObject = new S_SignalMapperObject(this);
            signalMapperObject->Month = monthName;
            signalMapperObject->Season = seasonKey;
            m_signalMapper->setMapping(checkBox, signalMapperObject);

            ui->seasonsMonthsLayout->addWidget(checkBox, row, column, Qt::AlignHCenter);

            m_checkBoxesMaps[monthName][seasonKey] = checkBox;

            column++;
        }

        row++;
    }

    foreach(S_Util::SeasonVariation seasonKey, S_Util::SeasonsMap.keys())
    {
        S_IntVector seasonMonths = formMain->getSeasonMonths(seasonKey);
        foreach(int monthKey, seasonMonths)
            m_checkBoxesMaps[S_Util::MonthsMap[monthKey]][seasonKey]->setCheckState(Qt::Checked);
    }

    connect(m_signalMapper, SIGNAL(mappedObject(QObject*)), this, SLOT(seasonsMonthsCheckBoxClicked(QObject*)));

    retranslateUi();

    uiChangeVisible();
}

void S_FormOptions::retranslateUi()
{
    headerMonth->setText(tr("Month"));
    headerSeason->setText(tr("Season"));

    QLabel* header;

    int column = 1;
    foreach(S_Util::SeasonVariation seasonKey, S_Util::SeasonsMap.keys())
    {
        header = headerSeasonsMap[seasonKey];
        header->setText(S_Util::getSeasonTranslation(S_Util::SeasonsMap[seasonKey]));

        column++;
    }

    // Rows
    int row = 2;
    foreach(int monthKey, S_Util::MonthsMap.keys())
    {
        const QString& monthName = S_Util::MonthsMap[monthKey];

        header = headerMonthsMap[monthKey];
        header->setText(S_Util::getMonthTranslation(monthName));

        row++;
    }

}

S_FormOptions::~S_FormOptions()
{
    delete ui;
}

void S_FormOptions::changeEvent(QEvent* event)
{
    QWidget::changeEvent(event);

    switch (event->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        retranslateUi();
        break;
    default:
        break;
   }
}

//void S_FormOptions::on_pushButtonR_clicked()
//{
//    S_FormMain* formMain = (S_FormMain*)parent();
//    formMain->setLanguageRussian();
//}

//void S_FormOptions::on_pushButtonE_clicked()
//{
//    S_FormMain* formMain = (S_FormMain*)parent();
//    formMain->setLanguageEnglish();
//}

void S_FormOptions::accept()
{
    S_FormMain* formMain = (S_FormMain*)parent();
    formMain->setPassCompletelyTransparentTiles(ui->passCompletelyTransparentTilesCheckBox->isChecked());
    formMain->setPassBrokenTiles(ui->passBrokenTilesCheckBox->isChecked());
    formMain->setSingleDestinationImage(ui->singleDestinationImageCheckBox->isChecked());
    formMain->setVerticalMirrorSourceTiles(ui->verticalMirrorSourceTilesCheckBox->isChecked());

    formMain->setImageMaxSizeMultiplicity(m_imageMaxSizeMultiplicity);

    formMain->setDrawDebugLabels(ui->drawDebugLabelsCheckBox->isChecked());
    formMain->setExcludeTilesListFile(ui->excludeTilesListFileLineEdit->text());

    formMain->setResampleDestinationFiles(ui->resampleDestinationFilesCheckBox->isChecked());

    S_Util::ResampleVersion resampleVersion = S_Util::ResampleVersion_Invalid;
    if(ui->resampleVersionRTMRadioButton->isChecked())
        resampleVersion = S_Util::ResampleVersion_RTM;
    else if(ui->resampleVersionSP1ARadioButton->isChecked())
        resampleVersion = S_Util::ResampleVersion_SP1A;
    else if(ui->resampleVersionXpackRadioButton->isChecked())
        resampleVersion = S_Util::ResampleVersion_Xpack;

    formMain->setResampleVersion(resampleVersion);

    foreach(S_Util::SeasonVariation seasonKey, S_Util::SeasonsMap.keys())
    {
        S_IntVector seasonMonths;
        foreach(int monthKey, S_Util::MonthsMap.keys())
            if(m_checkBoxesMaps[S_Util::MonthsMap[monthKey]][seasonKey]->checkState() == Qt::Checked)
                seasonMonths.append(monthKey);

        formMain->setSeasonMonths(seasonKey, seasonMonths);
    }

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

void S_FormOptions::on_excludeTilesListFileToolButton_clicked()
{
    QString dirPath;
    QString excludeTilesListFile = ui->excludeTilesListFileLineEdit->text();
    if(!excludeTilesListFile.isEmpty())
        dirPath = QFileInfo(excludeTilesListFile).absolutePath();
    else
        dirPath = QCoreApplication::applicationDirPath();

    QString fileName = QFileDialog::getOpenFileName(this, tr("Open exclude tiles list file"),
                                                    dirPath,
                                                    tr("Text documents (*.txt)"));
    if(!fileName.isNull())
        ui->excludeTilesListFileLineEdit->setText(QDir::toNativeSeparators(fileName));
}

void S_FormOptions::seasonsMonthsCheckBoxClicked(QObject* object)
{
    S_SignalMapperObject* signalMapperObject = (S_SignalMapperObject*)object;

    S_SeasonVariationCheckBoxMap& checkBoxesMap = m_checkBoxesMaps[signalMapperObject->Month];
    if(checkBoxesMap[signalMapperObject->Season]->checkState() == Qt::Checked)
        foreach(S_Util::SeasonVariation season, checkBoxesMap.keys())
            if(season != signalMapperObject->Season && checkBoxesMap[season]->checkState() == Qt::Checked)
                checkBoxesMap[season]->setCheckState(Qt::Unchecked);
}

void S_FormOptions::on_resampleDestinationFilesCheckBox_clicked()
{
    uiChangeVisible();
}

void S_FormOptions::uiChangeVisible()
{
    ui->resampleVersionWidget->setEnabled(ui->resampleDestinationFilesCheckBox->isChecked());
}
