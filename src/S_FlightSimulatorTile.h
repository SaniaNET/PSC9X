#ifndef S_FLIGHTSIMULATORTILE_H
#define S_FLIGHTSIMULATORTILE_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QImage>

class S_FlightSimulatorTile;

typedef QMap<QString, S_FlightSimulatorTile*> S_FlightSimulatorTileMap;

//

struct S_TileDescription
{
    QString tileName;
    double ulxMap;
    double ulyMap;
};

typedef QMap<QString, S_TileDescription*> S_TileDescriptionMap;

//

class S_BuilderThread;

class S_FlightSimulatorTile : public QObject
{
    Q_OBJECT
public:
    explicit S_FlightSimulatorTile(QString tileName, QObject *parent = 0);
    ~S_FlightSimulatorTile();

    void setFileName(QString fileName);
    QString getTileName();
    QString getFileName();

    bool saveDestinationTile(S_BuilderThread* builderThread, QString destinationFolder, int compressionQuality, bool singleDestinationImage, bool passCompletelyTransparentTiles, bool passBrokenTiles);
    QImage getImage(S_BuilderThread* builderThread, QString destinationTileFolder, bool singleDestinationImage, bool passCompletelyTransparentTiles, bool passBrokenTiles, S_TileDescriptionMap* destinationImages);
    void saveImage(S_BuilderThread* builderThread, QString destinationTileFolder, QImage image, S_TileDescriptionMap* destinationImages);

    S_FlightSimulatorTileMap childTiles;

signals:

public slots:

private:
    void calculateCoordinates();
    void deleteDestinationImages(S_TileDescriptionMap* destinationImages);

    QString m_tileName;
    int m_tileNameLength;
    int m_lod;
    double m_lonLeft;
    double m_lonRight;
    double m_latDown;
    double m_latUp;
    QString m_fileName;
};

#endif // S_FLIGHTSIMULATORTILE_H
