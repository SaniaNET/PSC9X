#include "S_FormMain.h"
#include "ui_S_FormMain.h"

#include <QMessageBox>
#include <QFileDialog>
#include <QFileInfo>
#include "S_FormAbout.h"
#include "S_FormOptions.h"
#include "S_FormAboutSquish.h"

//#include <QDebug>

#include <QLocale>

#include <QStyleFactory>
#include <QStyle>

S_FormMain::S_FormMain(QApplication* app, QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::S_FormMain)
{
    m_app = app;

    m_localeRussian = "ru_RU";

    ui->setupUi(this);

    // Defaults
    m_passCompletelyTransparentTiles = true;
    m_passBrokenTiles = true;
    m_singleDestinationImage = false;
    m_verticalMirrorSourceTiles = false;
    m_imageMaxSizeMultiplicity = 5;
    m_drawDebugLabels = false;

    m_resampleDestinationFiles = false;
    m_resampleVersion = S_Util::ResampleVersion_Xpack;

//    m_seasonsMonths.insert(S_Util::SeasonVariation_Spring, S_IntVector());
//    m_seasonsMonths.insert(S_Util::SeasonVariation_Summer, S_IntVector());
//    m_seasonsMonths.insert(S_Util::SeasonVariation_Fall, S_IntVector());
//    m_seasonsMonths.insert(S_Util::SeasonVariation_Winter, S_IntVector());
//    m_seasonsMonths.insert(S_Util::SeasonVariation_HardWinter, S_IntVector());

    bool seasonsMonthsIsSet = false;

    m_currentLocaleName = QLocale::system().name();

    applicationSettings(false, &seasonsMonthsIsSet);

    setTranslator(m_currentLocaleName);

    if(!seasonsMonthsIsSet)
    {
        S_IntVector& summerMonths = m_seasonsMonths[S_Util::SeasonVariation_Summer];
        foreach(int i, S_Util::MonthsMap.keys())
            summerMonths.append(i);
    }

    m_builderThread = NULL;
    m_resamplerThread = NULL;

    m_mainFormMutex = new QMutex();

    // Styles
    m_styleActionSignalMapper = new QSignalMapper(this);

    foreach(QString key, QStyleFactory::keys())
    {
        QAction* styleAction = new QAction(this);

        styleActionMap.insert(key, styleAction);

        connect(styleAction, SIGNAL(triggered()), m_styleActionSignalMapper, SLOT(map()));

//        QString* sender = new QString(key);

        m_styleActionSignalMapper->setMapping(styleAction, (QObject*)(new QString(key)));

        styleAction->setText(key);
        styleAction->setCheckable(true);
        ui->menu_File_Style->addAction(styleAction);
    }

    connect(m_styleActionSignalMapper, SIGNAL(mappedObject(QObject*)), this, SLOT(actionStyleTiggered(QObject*)));

    markCurrentStyleAction();
}

S_FormMain::~S_FormMain()
{
    applicationSettings(true);

    delete m_mainFormMutex;

//    clearMaps();

    delete ui;
}

void S_FormMain::actionStyleTiggered(QObject* object)
{
    setCurrentStyle(*((QString*)object));
}

void S_FormMain::applicationSettings(bool write, bool* seasonsMonthsIsSet)
{
    QFileInfo fileInfo(QCoreApplication::applicationFilePath());

    QString iniFileName = QDir::toNativeSeparators(fileInfo.absolutePath()) + QDir::separator() + fileInfo.completeBaseName() + ".ini";

    QSettings settings(iniFileName, QSettings::IniFormat);
    if(write)
        settings.clear();

    QString settingsKey;

    settingsKey = "SourceFolder";
    if(write)
        settings.setValue(settingsKey, getSourceFolder());
    else if(settings.contains(settingsKey))
        setSourceFolder(settings.value(settingsKey).toString());

    settingsKey = "DestinationFolder";
    if(write)
        settings.setValue(settingsKey, getDestinationFolder());
    else if(settings.contains(settingsKey))
        setDestinationFolder(settings.value(settingsKey).toString());

    settingsKey = "BglQmidLevel";
    if(write)
        settings.setValue(settingsKey, getBglQmidLevel());
    else if(settings.contains(settingsKey))
        setBglQmidLevel(settings.value(settingsKey).toInt());

    settingsKey = "CompressionQuality";
    if(write)
        settings.setValue(settingsKey, getCompressionQuality());
    else if(settings.contains(settingsKey))
        setCompressionQuality(settings.value(settingsKey).toInt());

    settingsKey = "Options/SingleDestinationImage";
    if(write)
        settings.setValue(settingsKey, getSingleDestinationImage());
    else if(settings.contains(settingsKey))
        setSingleDestinationImage(settings.value(settingsKey).toBool());

    settingsKey = "Options/PassCompletelyTransparentTiles";
    if(write)
        settings.setValue(settingsKey, getPassCompletelyTransparentTiles());
    else if(settings.contains(settingsKey))
        setPassCompletelyTransparentTiles(settings.value(settingsKey).toBool());

    settingsKey = "Options/PassBrokenTiles";
    if(write)
        settings.setValue(settingsKey, getPassBrokenTiles());
    else if(settings.contains(settingsKey))
        setPassBrokenTiles(settings.value(settingsKey).toBool());

    settingsKey = "Options/VerticalMirrorSourceTiles";
    if(write)
        settings.setValue(settingsKey, getVerticalMirrorSourceTiles());
    else if(settings.contains(settingsKey))
        setVerticalMirrorSourceTiles(settings.value(settingsKey).toBool());

    settingsKey = "Options/ImageMaxSizeMultiplicity";
    if(write)
        settings.setValue(settingsKey, getImageMaxSizeMultiplicity());
    else if(settings.contains(settingsKey))
        setImageMaxSizeMultiplicity(settings.value(settingsKey).toInt());

    settingsKey = "Options/DrawDebugLabels";
    if(write)
        settings.setValue(settingsKey, getDrawDebugLabels());
    else if(settings.contains(settingsKey))
        setDrawDebugLabels(settings.value(settingsKey).toBool());

    settingsKey = "Options/ExcludeTilesListFile";
    if(write)
        settings.setValue(settingsKey, getExcludeTilesListFile());
    else if(settings.contains(settingsKey))
        setExcludeTilesListFile(settings.value(settingsKey).toString());

    settingsKey = "Options/ResampleDestinationFiles";
    if(write)
        settings.setValue(settingsKey, getResampleDestinationFiles());
    else if(settings.contains(settingsKey))
        setResampleDestinationFiles(settings.value(settingsKey).toBool());

    settingsKey = "Options/ResampleVersion";
    if(write)
    {
        foreach(QString resampleVersionString, S_Util::ResampleVersionMap.keys())
            if(S_Util::ResampleVersionMap[resampleVersionString] == getResampleVersion())
            {
                settings.setValue(settingsKey, resampleVersionString);
                break;
            }
    }
    else if(settings.contains(settingsKey))
    {
        QString resampleVersionString = settings.value(settingsKey).toString();
        if(S_Util::ResampleVersionMap.keys().contains(resampleVersionString))
            setResampleVersion(S_Util::ResampleVersionMap[resampleVersionString]);
    }

    { // Block
        S_IntVector usedMonths;

        foreach(S_Util::SeasonVariation season, S_Util::SeasonsMap.keys())
        {
            settingsKey = "Seasons/" + S_Util::SeasonsMap[season];
            if(write)
            {
                settings.setValue(settingsKey, S_Util::getMonthsString(getSeasonMonths(season)));
            }
            else if(settings.contains(settingsKey))
            {
                if(seasonsMonthsIsSet)
                    *seasonsMonthsIsSet = true;

                S_IntVector verifiedMonthsVector;
                foreach(int i, S_Util::getMonthsVector(settings.value(settingsKey).toString()))
                    if(!usedMonths.contains(i))
                    {
                        verifiedMonthsVector.append(i);
                        usedMonths.append(i);
                    }

                setSeasonMonths(season, verifiedMonthsVector);
            }
        }
    }

    settingsKey = "Misc/Style";
    if(write)
        settings.setValue(settingsKey, getCurrentStyle());
    else if(settings.contains(settingsKey))
        setCurrentStyle(settings.value(settingsKey).toString());

    settingsKey = "Misc/Locale";
    if(write)
        settings.setValue(settingsKey, m_currentLocaleName);
    else if(settings.contains(settingsKey))
        m_currentLocaleName = settings.value(settingsKey).toString();

    if(write)
        settings.sync();
}

// Get - Set -->

QString S_FormMain::getSourceFolder()
{
    return ui->sourceFolderLineEdit->text();
}

void S_FormMain::setSourceFolder(const QString& sourceFolder)
{
    if(getSourceFolder() != sourceFolder)
        ui->sourceFolderLineEdit->setText(sourceFolder);
}

QString S_FormMain::getDestinationFolder()
{
    return ui->destinationFolderLineEdit->text();
}

void S_FormMain::setDestinationFolder(const QString& destinationFolder)
{
    if(getDestinationFolder() != destinationFolder)
        ui->destinationFolderLineEdit->setText(destinationFolder);
}

int S_FormMain::getBglQmidLevel()
{
    return ui->bglQmidLevelSpinBox->value();
}

void S_FormMain::setBglQmidLevel(int bglQmidLevel)
{
    if(getBglQmidLevel() != bglQmidLevel)
        ui->bglQmidLevelSpinBox->setValue(bglQmidLevel);
}

int S_FormMain::getCompressionQuality()
{
    return ui->compressionQualitySpinBox->value();
}

void S_FormMain::setCompressionQuality(int compressionQuality)
{
    if(getCompressionQuality() != compressionQuality)
        ui->compressionQualitySpinBox->setValue(compressionQuality);
}

bool S_FormMain::getSingleDestinationImage()
{
    return m_singleDestinationImage;
}

void S_FormMain::setSingleDestinationImage(bool singleDestinationImage)
{
    if(getSingleDestinationImage() != singleDestinationImage)
        m_singleDestinationImage = singleDestinationImage;
}

bool S_FormMain::getPassCompletelyTransparentTiles()
{
    return m_passCompletelyTransparentTiles;
}

void S_FormMain::setPassCompletelyTransparentTiles(bool passCompletelyTransparentTiles)
{
    if(getPassCompletelyTransparentTiles() != passCompletelyTransparentTiles)
        m_passCompletelyTransparentTiles = passCompletelyTransparentTiles;
}

bool S_FormMain::getPassBrokenTiles()
{
    return m_passBrokenTiles;
}

void S_FormMain::setPassBrokenTiles(bool passBrokenTiles)
{
    if(getPassBrokenTiles() != passBrokenTiles)
        m_passBrokenTiles = passBrokenTiles;
}

bool S_FormMain::getVerticalMirrorSourceTiles()
{
    return m_verticalMirrorSourceTiles;
}

void S_FormMain::setVerticalMirrorSourceTiles(bool verticalMirrorSourceTiles)
{
    if(getVerticalMirrorSourceTiles() != verticalMirrorSourceTiles)
        m_verticalMirrorSourceTiles = verticalMirrorSourceTiles;
}

int S_FormMain::getImageMaxSizeMultiplicity()
{
    return m_imageMaxSizeMultiplicity;
}

void S_FormMain::setImageMaxSizeMultiplicity(int imageMaxSizeMultiplicity)
{
    if(getImageMaxSizeMultiplicity() != imageMaxSizeMultiplicity)
        m_imageMaxSizeMultiplicity = imageMaxSizeMultiplicity;
}

bool S_FormMain::getDrawDebugLabels()
{
    return m_drawDebugLabels;
}

void S_FormMain::setDrawDebugLabels(bool drawDebugLabels)
{
    if(getDrawDebugLabels() != drawDebugLabels)
        m_drawDebugLabels = drawDebugLabels;
}

QString S_FormMain::getExcludeTilesListFile()
{
    return m_excludeTilesListFile;
}

void S_FormMain::setExcludeTilesListFile(const QString& excludeTilesListFile)
{
    if(getExcludeTilesListFile() != excludeTilesListFile)
        m_excludeTilesListFile = excludeTilesListFile;
}

bool S_FormMain::getResampleDestinationFiles()
{
    return m_resampleDestinationFiles;
}

void S_FormMain::setResampleDestinationFiles(bool resampleDestinationFiles)
{
    if(getResampleDestinationFiles() != resampleDestinationFiles)
        m_resampleDestinationFiles = resampleDestinationFiles;
}

S_Util::ResampleVersion S_FormMain::getResampleVersion()
{
    return m_resampleVersion;
}

void S_FormMain::setResampleVersion(S_Util::ResampleVersion resampleVersion)
{
    if(getResampleVersion() != resampleVersion)
        m_resampleVersion = resampleVersion;
}

S_IntVector S_FormMain::getSeasonMonths(S_Util::SeasonVariation season)
{
    return m_seasonsMonths[season];
}

void S_FormMain::setSeasonMonths(S_Util::SeasonVariation season, S_IntVector& value)
{
    m_seasonsMonths[season] = value;
}

//

int S_FormMain::getProgressBarValue()
{
    return ui->progressBar->value();
}

void S_FormMain::setProgressBarValue(int value)
{
    if(ui->progressBar->value() != value)
        ui->progressBar->setValue(value);

//    m_app->processEvents();
}

QString S_FormMain::getCurrentStyle()
{
    return QApplication::style()->objectName();
}

void S_FormMain::setCurrentStyle(QString styleName)
{
    if(styleName.isEmpty())
        return;

    QStyle* style = QStyleFactory::create(styleName);
    if(style)
        QApplication::setStyle(style);
}

// Get - Set <--

void S_FormMain::on_actionAboutQt_triggered()
{
    QMessageBox::aboutQt(this);
}

void S_FormMain::on_actionExit_triggered()
{
    close();
}

void S_FormMain::on_sourceFolderToolButton_clicked()
{
    setSourceFolder(selectFolder(getSourceFolder(), tr("Select source folder")));
}

void S_FormMain::on_destinationFolderToolButton_clicked()
{
    setDestinationFolder(selectFolder(getDestinationFolder(), tr("Select destination folder")));
}

QString S_FormMain::selectFolder(const QString& dir, const QString& caption)
{
    QString newDir = QFileDialog::getExistingDirectory(this, caption, dir);
    return newDir.isEmpty() ? dir : QDir::toNativeSeparators(newDir);
}

void S_FormMain::on_convertPushButton_clicked()
{
    if(m_builderThread || m_resamplerThread)
        return;

//    clearMaps();

    setProgressText("");
    m_breakConversion = false;

    m_resampleVersionCurrent = getResampleVersion();

    m_builderThread = new S_BuilderThread(this, &m_srcTilesMap, &m_dstTilesMap);
    connect(m_builderThread, SIGNAL(finished()), this, SLOT(builderThreadFinished()));
    connect(m_builderThread, SIGNAL(progressTextChanged(QString)), this, SLOT(setProgressText(QString)));
    connect(m_builderThread, SIGNAL(progressBarValueChanged(int)), this, SLOT(setProgressBarValue(int)));
    connect(m_builderThread, SIGNAL(appendLogText(QString)), this, SLOT(appendLogText(QString)));
    connect(m_builderThread, SIGNAL(conversionCompleted(S_StringVector)), this, SLOT(conversionCompleted(S_StringVector)));

    m_builderThread->start();
}

S_Util::ResampleVersion S_FormMain::getResampleVersionCurrent()
{
    return m_resampleVersionCurrent;
}

void S_FormMain::builderThreadFinished()
{
//    delete m_builderThread;
    m_builderThread->deleteLater();
    m_builderThread = NULL;

    clearMaps();
}

void S_FormMain::clearMaps()
{
    foreach(S_FlightSimulatorTile *tile, m_dstTilesMap)
        delete tile;

    m_dstTilesMap.clear();
    m_srcTilesMap.clear();
}

void S_FormMain::setProgressText(QString progressText)
{
    ui->progressTextLabel->setText(progressText);

//    m_app->processEvents();
}

void S_FormMain::appendLogText(QString logText)
{
    ui->logPlainTextEdit->appendPlainText(logText);

//    m_app->processEvents();
}

void S_FormMain::conversionCompleted(S_StringVector infFileNames)
{
    if(m_breakConversion)
        return;

    if(!getResampleDestinationFiles())
        return;

    m_resamplerThread = new S_ResamplerThread(this);
    m_resamplerThread->setInfFileNames(infFileNames);
    connect(m_resamplerThread, SIGNAL(finished()), this, SLOT(resamplerThreadFinished()));
    connect(m_resamplerThread, SIGNAL(progressTextChanged(QString)), this, SLOT(setProgressText(QString)));
    connect(m_resamplerThread, SIGNAL(progressBarValueChanged(int)), this, SLOT(setProgressBarValue(int)));
    connect(m_resamplerThread, SIGNAL(appendLogText(QString)), this, SLOT(appendLogText(QString)));
    m_resamplerThread->start();
}

void S_FormMain::resamplerThreadFinished()
{
//    ui->logPlainTextEdit->appendPlainText("resamplerThreadFinished");

//    delete m_resamplerThread;
    m_resamplerThread->deleteLater();
    m_resamplerThread = NULL;
}

void S_FormMain::on_breakPushButton_clicked()
{
    m_mainFormMutex->lock();
    m_breakConversion = true;
    m_mainFormMutex->unlock();
}

QMutex* S_FormMain::getMainFormMutex()
{
    return m_mainFormMutex;
}

bool* S_FormMain::getBreakConversionPointer()
{
    return &m_breakConversion;
}

void S_FormMain::on_actionAboutPSC9X_triggered()
{
    S_FormAbout formAbout(this);
    formAbout.setModal(true);
    formAbout.exec();
}

void S_FormMain::on_actionOptions_triggered()
{
    S_FormOptions formOptions(this);
    formOptions.setModal(true);
    formOptions.exec();
}

void S_FormMain::on_actionLanguageEnglish_triggered()
{
    setLanguageEnglish();
}

void S_FormMain::on_actionLanguageRussian_triggered()
{
    setLanguageRussian();
}

void S_FormMain::setLanguageEnglish()
{
    setTranslator("");
}

void S_FormMain::setLanguageRussian()
{
    setTranslator(m_localeRussian);
}

void S_FormMain::setTranslator(QString localeName)
{
    foreach (QTranslator* t, m_translators) {
        m_app->removeTranslator(t);
        delete t;
    }

    m_translators.clear();

    m_currentLocaleName = "";

    if(!localeName.isEmpty())
    {
        QTranslator* qtTranslator = new QTranslator;
        if(qtTranslator->load(QLatin1String(":/PSC9X_translations/qtbase_") + localeName))
        {
            m_app->installTranslator(qtTranslator);
            m_translators.append(qtTranslator);

            m_currentLocaleName = localeName;
        }
        else
            delete qtTranslator;

        QTranslator* appTranslator = new QTranslator;
        if(appTranslator->load(QLatin1String(":/PSC9X_translations/PSC9X_") + localeName))
        {
            m_app->installTranslator(appTranslator);
            m_translators.append(appTranslator);

            m_currentLocaleName = localeName;
        }
        else
            delete appTranslator;
    }

    bool isLanguageRussian = (localeName == m_localeRussian);
    bool isLanguageEnglish = !isLanguageRussian;

    ui->actionLanguageRussian->setChecked(isLanguageRussian);
    ui->actionLanguageEnglish->setChecked(isLanguageEnglish);
}

void S_FormMain::closeEvent(QCloseEvent *event)
{
    if(m_builderThread || m_resamplerThread)
    {
        event->ignore();
        QMessageBox::warning(this, tr("Warning"), tr("Application closing is impossible until termination of conversion process."));
    }
    else
    {
        event->accept();
    }
}

void S_FormMain::changeEvent(QEvent* event)
{
    QWidget::changeEvent(event);

    switch (event->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    case QEvent::StyleChange:
        markCurrentStyleAction();
        break;
    default:
        break;
   }
}

void S_FormMain::markCurrentStyleAction()
{
    QString styleName = getCurrentStyle();

    foreach(QString key, styleActionMap.keys())
        styleActionMap[key]->setChecked(key.toLower() == styleName);
}

void S_FormMain::on_actionAboutSquish_triggered()
{
    S_FormAboutSquish formAboutSquish(this);
    formAboutSquish.setModal(true);
    formAboutSquish.exec();
}
