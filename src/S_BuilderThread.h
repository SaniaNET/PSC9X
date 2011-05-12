#ifndef S_BUILDERTHREAD_H
#define S_BUILDERTHREAD_H

#include <QThread>

#include "S_FlightSimulatorTile.h"
#include <QString>
#include <QMutex>

class S_BuilderThread : public QThread
{
    Q_OBJECT
public:
    explicit S_BuilderThread(QObject* parent, S_FlightSimulatorTileMap* srcTilesMap, S_FlightSimulatorTileMap* dstTilesMap);
    void run();

    int getTotalTilesCount();
    int getCurrentTilesCount();
    void setCurrentTilesCount(int currentTilesCount);

    void emitSignalProgressBarValueChanged(int value);
    void emitSignalAppendLogText(QString logText);
    void progressReset();

    bool breakConversion();

private:
    S_FlightSimulatorTileMap* m_srcTilesMap;
    S_FlightSimulatorTileMap* m_dstTilesMap;

    QString m_sourceFolder;
    QString m_destinationFolder;
    int m_bglQmidLevel;
    int m_compressionQuality;
    bool m_singleDestinationImage;
    bool m_passCompletelyTransparentTiles;
    bool m_passBrokenTiles;
    bool m_verticalMirrorSourceTiles;
    int m_imageMaxSizeMultiplicity;
    bool m_drawDebugLabels;
    QString m_excludeTilesListFile;

    quint64 m_totalTilesCount;
    quint64 m_currentTilesCount;

    QMutex* m_mainFormMutex;
    bool* m_breakConversionPointer;

signals:
    void progressTextChanged(QString progressText);
    void progressBarValueChanged(int value);
    void appendLogText(QString logText);

public slots:

};

#endif // S_BUILDERTHREAD_H
