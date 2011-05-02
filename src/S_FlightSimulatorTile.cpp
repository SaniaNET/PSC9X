#include "S_FlightSimulatorTile.h"
#include "S_BuilderThread.h"

#include <QDir>
#include "S_FlightSimulatorBMPReader.h"
#include <QPainter>
#include <QTextStream>

S_FlightSimulatorTile::S_FlightSimulatorTile(QString tileName, QObject *parent) :
    QObject(parent)
{
    m_tileName = tileName;
    m_tileNameLength = m_tileName.length();
    m_lod = m_tileNameLength - 2;
    calculateCoordinates();
}

S_FlightSimulatorTile::~S_FlightSimulatorTile()
{
    foreach(S_FlightSimulatorTile *tile, childTiles)
        delete tile;

    childTiles.clear();
}

void S_FlightSimulatorTile::calculateCoordinates()
{
    if(m_lod < 0)
    {
        m_lonLeft = 0;
        m_lonRight = 0;
        m_latDown = 0;
        m_latUp = 0;
        return;
    }

    QString lod0TileName = m_tileName.left(2);
    if(lod0TileName == "00" || lod0TileName == "01" || lod0TileName == "10")
    {
        m_latDown = 0;
        m_latUp = 90;
    }
    else
    {
        m_latDown = -90;
        m_latUp = 0;
    }

    if(lod0TileName == "00" || lod0TileName == "02")
    {
        m_lonLeft = -180;
        m_lonRight = -60;
    }
    else if(lod0TileName == "01" || lod0TileName == "03")
    {
        m_lonLeft = -60;
        m_lonRight = 60;
    }
    else
    {
        m_lonLeft = 60;
        m_lonRight = 180;
    }

    for(int i = 2; i < m_tileNameLength; ++i)
    {
        QChar tileNameChar = m_tileName[i];

        double lonMid = (m_lonLeft + m_lonRight) / 2.0;
        if(tileNameChar == '0' || tileNameChar == QChar('2'))
            m_lonRight = lonMid;
        else
            m_lonLeft = lonMid;

        double latMid = (m_latDown + m_latUp) / 2.0;
        if(tileNameChar == QChar('2') || tileNameChar == QChar('3'))
            m_latUp = latMid;
        else
            m_latDown = latMid;
    }
}

void S_FlightSimulatorTile::setFileName(QString fileName)
{
    m_fileName = fileName;
}

QString S_FlightSimulatorTile::getTileName()
{
    return m_tileName;
}

QString S_FlightSimulatorTile::getFileName()
{
    return m_fileName;
}

bool S_FlightSimulatorTile::saveDestinationTile(S_BuilderThread* builderThread, QString destinationFolder, int compressionQuality, bool singleDestinationImage, bool passCompletelyTransparentTiles, bool passBrokenTiles)
{
    QString sourceImagesFolderName = "Source";

    QString destinationTileFolder = destinationFolder + sourceImagesFolderName + QDir::separator() + m_tileName + QDir::separator();

    S_TileDescriptionMap destinationImages;

    QImage image = getImage(builderThread, destinationTileFolder, singleDestinationImage, passCompletelyTransparentTiles, passBrokenTiles, &destinationImages);
    if(!image.isNull())
        saveImage(builderThread, destinationTileFolder, image, &destinationImages);

    if(builderThread->breakConversion())
    {
        deleteDestinationImages(&destinationImages);
        return false;
    }

    if(destinationImages.count() == 0)
    {
        deleteDestinationImages(&destinationImages);
        return false;
    }

    // save .inf
    QFile infFile(destinationFolder + m_tileName + ".inf");
    if (infFile.open(QFile::WriteOnly | QFile::Truncate | QFile::Text))
    {
        QTextStream infFileStream(&infFile);
        infFileStream.setCodec("Windows-1251");

        bool moreThanOneImage = (destinationImages.count() > 1);
        if(moreThanOneImage)
        {
            infFileStream << "[Source]\n";
            infFileStream << "Type = MultiSource\n";
            infFileStream << "NumberOfSources = " + QString::number(destinationImages.count(), 'g', 25) << "\n";
            infFileStream << "\n";
        }
        int i = 1;
        foreach(S_TileDescription* tileDescription, destinationImages)
        {
            infFileStream << "[Source" << (moreThanOneImage ? QString::number(i, 'g', 25) : "") << "]" << "\n";
            infFileStream << "Type = TIFF" << "\n";
            infFileStream << "Layer = Imagery" << "\n";
            infFileStream << "SourceDir = \"" + destinationTileFolder + "\"" << "\n";
            infFileStream << "SourceFile = \"" + tileDescription->tileName + ".tif\"" << "\n";
            infFileStream << "ulxMap = " << QString::number(tileDescription->ulxMap, 'g', 25) << "\n";
            infFileStream << "ulyMap = " << QString::number(tileDescription->ulyMap, 'g', 25) << "\n";
            infFileStream << "xDim = 0.000057220458984375" << "\n";
            infFileStream << "yDim = 0.00004291534423828125" << "\n";
            infFileStream << "Variation = All" << "\n";
            infFileStream << "PixelIsPoint = 0" << "\n";
            infFileStream << "Channel_BlendMask = 3" << "\n";
            infFileStream << "NullValue = ,,,,0" << "\n";
            infFileStream << "\n";
            i++;
        }

        infFileStream << "[Destination]" << "\n";
        infFileStream << "DestDir = \"" << destinationFolder << "\"" << "\n";
        infFileStream << "LOD = Auto" << "\n";
        infFileStream << "DestBaseFileName = \"" << m_tileName << "\"" << "\n";
        infFileStream << "CompressionQuality = " << QString::number(compressionQuality, 'g', 25) << "\n";
        infFileStream.flush();

        infFile.close();
    }
    else
    {
        builderThread->emitSignalAppendLogText(tr("Tile \"%1\" .inf create error.").arg(m_tileName));
    }

    deleteDestinationImages(&destinationImages);
    return true;
}

QImage S_FlightSimulatorTile::getImage(S_BuilderThread* builderThread, QString destinationTileFolder, bool singleDestinationImage, bool passCompletelyTransparentTiles, bool passBrokenTiles, S_TileDescriptionMap* destinationImages)
{
    if(builderThread->breakConversion())
        return QImage();

    // Block
    {
        int totalTilesCount = builderThread->getTotalTilesCount();
        int currentTilesCount = builderThread->getCurrentTilesCount();
        currentTilesCount++;
        builderThread->setCurrentTilesCount(currentTilesCount);

        builderThread->emitSignalProgressBarValueChanged(currentTilesCount * 100 / totalTilesCount);
    }

    if(m_lod == 13)
    {
        S_FlightSimulatorBMPReader flightSimulatorBMPReader(m_fileName);
        QImage image;
        bool imageCompletelyTransparent = false;
        if(flightSimulatorBMPReader.readImage())
        {
            imageCompletelyTransparent = flightSimulatorBMPReader.isImageTransparent();
            // TODO: 32 - 24 bit convert
            image = flightSimulatorBMPReader.getImage();
            if(image.width() != 256 || image.height() != 256)
            {
//                builderThread->emitSignalAppendLogText(tr("BMP tile \"%1\" image dimensions not 256x256.").arg(m_tileName) + ", X:" + QString::number(m_lonLeft, 'g', 25) + ", Y:" + QString::number(m_latUp, 'g', 25));
                builderThread->emitSignalAppendLogText(tr("BMP tile \"%1\" image dimensions not 256x256.").arg(m_tileName));
                image = QImage();
            }
        }
        else
        {
            builderThread->emitSignalAppendLogText(tr("BMP tile \"%1\" read error: ").arg(m_tileName) + flightSimulatorBMPReader.getErrorMessage() + ".");
        }

        if(image.isNull()) // TODO Black remove
        {
            if(!passBrokenTiles)
            {
                image = QImage(256, 256, QImage::Format_ARGB32);
                image.fill(qRgba(255, 255, 255, 255));
            }
        }
        else if(passCompletelyTransparentTiles && imageCompletelyTransparent)
        {
            image = QImage();
        }

        return image;
    }

    int imageSideSize = (256 << (13 - m_lod));
    int imageHalfSideSize = (imageSideSize >> 1);

    QImage fourImages[4];
    bool allFourImagesOk = true;
    for(int i = 0; i < 4; ++i)
    {
        if(builderThread->breakConversion())
            break;

        QString childTileName = m_tileName + QString::number(i);
        if(childTiles.contains(childTileName))
        {
            fourImages[i] = childTiles[childTileName]->getImage(builderThread, destinationTileFolder, singleDestinationImage, passCompletelyTransparentTiles, passBrokenTiles, destinationImages);
        }

        if(fourImages[i].isNull())
        {
            if(singleDestinationImage)
            {
                fourImages[i] = QImage(imageHalfSideSize, imageHalfSideSize, QImage::Format_ARGB32);
                fourImages[i].fill(qRgba(0, 0, 0, 0));
            }
            else
                allFourImagesOk = false;
        }
    }

    if(builderThread->breakConversion())
        return QImage();

    if(allFourImagesOk)
    {
        QImage image(imageSideSize, imageSideSize, QImage::Format_ARGB32);
        QPainter p;

        if(!p.begin(&image))
        {
            builderThread->emitSignalAppendLogText(tr("Tile \"%1\" begin painting error.").arg(m_tileName));
            return QImage();
        }

        for(int i = 0; i < 4; ++i)
        {
            if(builderThread->breakConversion())
                break;

            int dx, dy;
            if(i == 0 || i == 2)
                dx = 0;
            else
                dx = imageHalfSideSize;
            if(i == 0 || i == 1)
                dy = 0;
            else
                dy = imageHalfSideSize;

            p.drawImage(dx, dy, fourImages[i]);

            fourImages[i] = QImage();
        }

        if(builderThread->breakConversion())
            return QImage();

        return image;
    }
    else
    {
        for(int i = 0; i < 4; ++i)
        {
            if(builderThread->breakConversion())
                break;

            if(!fourImages[i].isNull())
            {
                QString childTileName = m_tileName + QString::number(i);
                childTiles[childTileName]->saveImage(builderThread, destinationTileFolder, fourImages[i], destinationImages);
            }
        }

        return QImage();
    }
}

void S_FlightSimulatorTile::saveImage(S_BuilderThread* builderThread, QString destinationTileFolder, QImage image, S_TileDescriptionMap* destinationImages)
{
    if(builderThread->breakConversion())
        return;

    QDir dir;
    if(!dir.exists(destinationTileFolder))
        dir.mkpath(destinationTileFolder); // TODO ERR

    if(image.save(destinationTileFolder + m_tileName + ".tif", "TIFF", 100))
    {
        S_TileDescription* tileDescription = new S_TileDescription;
        tileDescription->tileName = m_tileName;
        tileDescription->ulxMap = m_lonLeft;
        tileDescription->ulyMap = m_latUp;

        destinationImages->insert(m_tileName, tileDescription);
    }
    else
        builderThread->emitSignalAppendLogText(tr("Tile \"%1\" save error.").arg(m_tileName));
}

void S_FlightSimulatorTile::deleteDestinationImages(S_TileDescriptionMap* destinationImages)
{
    foreach(S_TileDescription* tileDescription, *destinationImages)
        delete tileDescription;

    destinationImages->clear();
}
