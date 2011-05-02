#ifndef S_DESTINATIONIMAGESBUILDER_H
#define S_DESTINATIONIMAGESBUILDER_H

#include <QThread>

#include "S_FlightSimulatorTile.h"
#include <QString>

class S_DestinationImagesBuilder : public QThread
{
    Q_OBJECT
public:
    explicit S_DestinationImagesBuilder(S_FlightSimulatorTileMap* dstTilesMap, QString destinationFolder, int compressionQuality, bool singleDestinationImage, QObject *parent = 0);
    void run();

signals:

public slots:

private:
    S_FlightSimulatorTileMap* m_dstTilesMap;
    QString m_destinationFolder;
    int m_compressionQuality;
    bool m_singleDestinationImage;
};

#endif // S_DESTINATIONIMAGESBUILDER_H
