#ifndef S_FLIGHTSIMULATORTILE_H
#define S_FLIGHTSIMULATORTILE_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QList>
#include <QImage>
#include "S_Image.h"
#include "S_Util.h"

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
    QString tileSeasonVariation;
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
    int imageMaxSizeMultiplicity;
    bool drawDebugLabels;
    bool verticalMirrorSourceTiles;
};

//

class S_BuilderThread;

struct S_FlightSimulatorTileInternalParameters;

class S_FlightSimulatorTile : public QObject
{
    Q_OBJECT
public:

    explicit S_FlightSimulatorTile(const QString& tileName, QObject *parent = 0);
    ~S_FlightSimulatorTile();

    void setFileName(const QString& fileName, const S_Util::SeasonVariation seasonVariation);
    QString getTileName();
    QString getFileName(const S_Util::SeasonVariation seasonVariation);

    bool saveDestinationTile(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters, S_StringVector& infFileNames);
    S_Image getImage(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters, S_FlightSimulatorTileInternalParameters& internalParameters);
    void saveImage(S_BuilderThread* builderThread, S_FlightSimulatorTileInternalParameters& internalParameters, S_Image& image);

    bool getContainsSeasonVariation(S_Util::SeasonVariation seasonVariation);
    void setContainsSeasonVariation(S_Util::SeasonVariation seasonVariation);

    void calculateSeasonMonths(S_BuilderThread* builderThread, S_Util::SeasonVariation season);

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

    S_SeasonVariationStringMap m_fileNames;

    S_SeasonVariationVector m_seasonsVariations;

    S_SeasonVariationIntVectorMap m_seasonsMonths;
};

struct S_FlightSimulatorTileInternalParameters
{
    QString destinationTileFolder;
    S_TileDescriptionMapMap* destinationImagesMap;
    S_Util::SeasonVariation seasonVariation;
};

#endif // S_FLIGHTSIMULATORTILE_H
