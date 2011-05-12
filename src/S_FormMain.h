#ifndef S_FORMMAIN_H
#define S_FORMMAIN_H

#include <QMainWindow>

#include <QLineEdit>
#include <QSettings>
#include "S_FlightSimulatorTile.h"
#include "S_BuilderThread.h"
#include <QMutex>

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
    void setSourceFolder(QString sourceFolder);
    QString getDestinationFolder();
    void setDestinationFolder(QString destinationFolder);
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
    void setExcludeTilesListFile(QString excludeTilesListFile);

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

    QString selectFolder(QString dir, QString caption);
    void applicationSettings(bool write);
    void clearMaps();
};

#endif // S_FORMMAIN_H
