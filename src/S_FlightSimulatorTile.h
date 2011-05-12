#ifndef S_FLIGHTSIMULATORTILE_H
#define S_FLIGHTSIMULATORTILE_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QImage>
#include "S_Image.h"

class S_FlightSimulatorTile;

typedef QMap<QString, S_FlightSimulatorTile*> S_FlightSimulatorTileMap;

//

struct S_TileDescription
{
    QString tileName;
    int imageSizeMultiplicity;
    bool imageIsOpaque;
    double ulxMap;
    double ulyMap;
};

typedef QMap<QString, S_TileDescription> S_TileDescriptionMap;

typedef QMap<int, S_TileDescriptionMap> S_TileDescriptionMapMap;

//

struct S_FlightSimulatorTileParameters
{
    QString destinationFolder;
    int compressionQuality;
    bool singleDestinationImage;
    bool passCompletelyTransparentTiles;
    bool passBrokenTiles;
    int imageMaxSize;
    bool drawDebugLabels;
};

struct S_FlightSimulatorTileInternalParameters
{
    QString destinationTileFolder;
    S_TileDescriptionMapMap* destinationImagesMap;
};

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

    bool saveDestinationTile(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters);
    S_Image getImage(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters, S_FlightSimulatorTileInternalParameters& internalParameters);
    void saveImage(S_BuilderThread* builderThread, S_FlightSimulatorTileInternalParameters& internalParameters, S_Image image);

    S_FlightSimulatorTileMap childTiles;

signals:

public slots:

private:
    void calculateCoordinates();

    QString m_tileName;
    int m_tileNameLength;
    int m_qmidLevel;
    double m_lonLeft;
    double m_lonRight;
    double m_latDown;
    double m_latUp;
    QString m_fileName;
};

#endif // S_FLIGHTSIMULATORTILE_H
