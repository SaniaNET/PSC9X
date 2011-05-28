#ifndef S_FORMMAIN_H
#define S_FORMMAIN_H

#include <QMainWindow>

#include <QLineEdit>
#include <QSettings>
#include "S_FlightSimulatorTile.h"
#include "S_BuilderThread.h"
#include <QMutex>
#include "S_Util.h"

namespace Ui {
    class S_FormMain;
}

class S_FormMain : public QMainWindow
{
    Q_OBJECT

public:
    explicit S_FormMain(QApplication* app, QWidget *parent = 0);
    ~S_FormMain();

    QString getSourceFolder();
    void setSourceFolder(const QString& sourceFolder);
    QString getDestinationFolder();
    void setDestinationFolder(const QString& destinationFolder);
    int getBglQmidLevel();
    void setBglQmidLevel(int bglQmidLevel);
    int getCompressionQuality();
    void setCompressionQuality(int compressionQuality);
    bool getSingleDestinationImage();
    void setSingleDestinationImage(bool singleDestinationImage);
    bool getPassCompletelyTransparentTiles();
    void setPassCompletelyTransparentTiles(bool passCompletelyTransparentTiles);
    bool getPassBrokenTiles();
    void setPassBrokenTiles(bool passBrokenTiles);
    bool getVerticalMirrorSourceTiles();
    void setVerticalMirrorSourceTiles(bool verticalMirrorSourceTiles);
    int getImageMaxSizeMultiplicity();
    void setImageMaxSizeMultiplicity(int imageMaxSizeMultiplicity);
    bool getDrawDebugLabels();
    void setDrawDebugLabels(bool drawDebugLabels);
    QString getExcludeTilesListFile();
    void setExcludeTilesListFile(const QString& excludeTilesListFile);
    S_IntVector getSeasonMonths(S_Util::SeasonVariation season);
    void setSeasonMonths(S_Util::SeasonVariation season, S_IntVector& value);

    int getProgressBarValue();

    QMutex* getMainFormMutex();
    bool* getBreakConversionPointer();

public slots:
    void builderThreadFinished();
    void setProgressText(QString progressText);
    void setProgressBarValue(int value);
    void appendLogText(QString logText);

private slots:
    void on_actionAboutQt_triggered();

    void on_actionExit_triggered();

    void on_sourceFolderToolButton_clicked();

    void on_destinationFolderToolButton_clicked();

    void on_convertPushButton_clicked();

    void on_breakPushButton_clicked();

    void on_actionAboutPSC9X_triggered();

    void on_actionOptions_triggered();

    void on_actionAboutSquish_triggered();

private:
    Ui::S_FormMain *ui;

    void closeEvent(QCloseEvent *event);

    bool m_singleDestinationImage;
    bool m_passCompletelyTransparentTiles;
    bool m_passBrokenTiles;
    bool m_verticalMirrorSourceTiles;
    int m_imageMaxSizeMultiplicity;
    bool m_drawDebugLabels;
    QString m_excludeTilesListFile;

    QApplication* m_app;
    S_FlightSimulatorTileMap m_srcTilesMap;
    S_FlightSimulatorTileMap m_dstTilesMap;
    S_BuilderThread* m_builderThread;

    QMutex* m_mainFormMutex;
    bool m_breakConversion;

    QString selectFolder(const QString& dir, const QString& caption);
    void applicationSettings(bool write, bool* seasonsMonthsIsSet = NULL);
    void clearMaps();

    S_SeasonVariationIntVectorMap m_seasonsMonths;
};

#endif // S_FORMMAIN_H
