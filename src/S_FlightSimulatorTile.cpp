#include "S_FlightSimulatorTile.h"
#include "S_BuilderThread.h"

#include <QDir>
#include "S_FlightSimulatorBMPReader.h"
#include <QPainter>
#include <QTextStream>
#include <QList>

S_FlightSimulatorTile::S_FlightSimulatorTile(const QString& tileName, QObject *parent) :
    QObject(parent)
{
    m_tileName = tileName;
    m_tileNameLength = m_tileName.length();
    m_qmidLevel = m_tileNameLength;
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
    if(m_qmidLevel < 2)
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

    char tileNameChar;
    double lonMid;
    double latMid;
    for(int i = 2; i < m_tileNameLength; ++i)
    {
        tileNameChar = m_tileName[i].toLatin1();

        lonMid = (m_lonLeft + m_lonRight) / 2.0;
        if(tileNameChar == '0' || tileNameChar == '2')
            m_lonRight = lonMid;
        else
            m_lonLeft = lonMid;

        latMid = (m_latDown + m_latUp) / 2.0;
        if(tileNameChar == '2' || tileNameChar == '3')
            m_latUp = latMid;
        else
            m_latDown = latMid;
    }
}

void S_FlightSimulatorTile::calculateSeasonMonths(S_BuilderThread* builderThread, S_Util::SeasonVariation season)
{
    m_seasonsMonths[season] = builderThread->getSeasonMonths(m_tileName, season);
}

void S_FlightSimulatorTile::setFileName(const QString& fileName, const S_Util::SeasonVariation seasonVariation)
{
    m_fileNames[seasonVariation] = fileName;
    setContainsSeasonVariation(seasonVariation);
}

QString S_FlightSimulatorTile::getTileName()
{
    return m_tileName;
}

QString S_FlightSimulatorTile::getFileName(const S_Util::SeasonVariation seasonVariation)
{
    return (m_fileNames.contains(seasonVariation) ? m_fileNames[seasonVariation] : QString());
}

bool S_FlightSimulatorTile::saveDestinationTile(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters, S_StringVector& infFileNames)
{
    QString sourceImagesFolderName = "Source";

    QString destinationTileFolder = parameters.destinationFolder + sourceImagesFolderName + QDir::separator() + m_tileName + QDir::separator();

    S_TileDescriptionMapMap destinationImagesMap;

    { // Block
        S_Image image;
        S_FlightSimulatorTileInternalParameters internalParameters;
        foreach(S_Util::SeasonVariation seasonVariation, S_Util::SeasonsVariations)
        {
            if(builderThread->breakConversion())
                break;

            if(getContainsSeasonVariation(seasonVariation))
            {
                internalParameters.destinationTileFolder = destinationTileFolder;
                internalParameters.destinationImagesMap = &destinationImagesMap;
                internalParameters.seasonVariation = seasonVariation;

                image = getImage(builderThread, parameters, internalParameters);
                if(!image.isNull())
                {
                    saveImage(builderThread, internalParameters, image);
                }
            }
        }
    }

    if(builderThread->breakConversion())
        return false;

    if(destinationImagesMap.count() == 0)
        return false;

    foreach(int imageSizeMultiplicity, destinationImagesMap.keys())
    {
        int divider = (1 << imageSizeMultiplicity);
        double xDim = 0.000057220458984375 / divider;
        double yDim = 0.00004291534423828125 / divider;

        S_TileDescriptionMap& destinationImages = (destinationImagesMap[imageSizeMultiplicity]);

        // save .inf's
        QString destBaseFileName = m_tileName + "_" + QString::number(13 + imageSizeMultiplicity);

        QString infFileName = parameters.destinationFolder + destBaseFileName + ".inf";
        QFile infFile(infFileName);
        if (infFile.open(QFile::WriteOnly | QFile::Truncate | QFile::Text))
        {
            QTextStream infFileStream(&infFile);
//            infFileStream.setCodec("Windows-1251");
            infFileStream.setEncoding(QStringConverter::System);

            bool moreThanOneImage = (destinationImages.count() > 1);
            if(moreThanOneImage)
            {
                infFileStream << "[Source]\n";
                infFileStream << "Type = MultiSource\n";
                infFileStream << "NumberOfSources = " + QString::number(destinationImages.count(), 'g', 25) << "\n";
                infFileStream << "\n";
            }
            int i = 1;
            foreach(S_TileDescription tileDescription, destinationImages)
            {
                infFileStream << "[Source" << (moreThanOneImage ? QString::number(i, 'g', 25) : "") << "]" << "\n";
                infFileStream << "Type = TIFF" << "\n";
                infFileStream << "Layer = Imagery" << "\n";
                infFileStream << "SourceDir = \"" + destinationTileFolder + "\"" << "\n";
                infFileStream << "SourceFile = \"" + tileDescription.tileName + ".tif\"" << "\n";
                infFileStream << "ulxMap = " << QString::number(tileDescription.ulxMap, 'g', 25) << "\n";
                infFileStream << "ulyMap = " << QString::number(tileDescription.ulyMap, 'g', 25) << "\n";
                infFileStream << "xDim = " << QString::number(xDim, 'f', 18 + imageSizeMultiplicity) << "\n";
                infFileStream << "yDim = " << QString::number(yDim, 'f', 20 + imageSizeMultiplicity) << "\n";
                infFileStream << "Variation = " << tileDescription.tileSeasonVariation << "\n";
                infFileStream << "PixelIsPoint = 0" << "\n";
                if(!tileDescription.imageIsOpaque)
                {
                    infFileStream << "Channel_BlendMask = 3" << "\n";
                    infFileStream << "NullValue = ,,,,0" << "\n";
                }
                infFileStream << "\n";
                i++;
            }

            infFileStream << "[Destination]" << "\n";
            infFileStream << "DestDir = \"" << parameters.destinationFolder << "\"" << "\n";
            infFileStream << "LOD = Auto" << "\n";
            infFileStream << "DestBaseFileName = \"" << destBaseFileName << "\"" << "\n";
            infFileStream << "CompressionQuality = " << QString::number(parameters.compressionQuality, 'g', 25) << "\n";
            infFileStream.flush();

            infFile.close();

            infFileNames.append(infFileName);
        }
        else
        {
            builderThread->emitSignalAppendLogText(tr("Tile \"%1\" .inf create error.").arg(m_tileName));
        }
    }

    return true;
}

S_Image S_FlightSimulatorTile::getImage(S_BuilderThread* builderThread, S_FlightSimulatorTileParameters& parameters, S_FlightSimulatorTileInternalParameters& internalParameters)
{
    if(builderThread->breakConversion())
        return S_Image();

    // Block
    {
        int totalTilesCount = builderThread->getTotalTilesCount();
        int currentTilesCount = builderThread->getCurrentTilesCount();
        currentTilesCount++;
        builderThread->setCurrentTilesCount(currentTilesCount);

        builderThread->emitSignalProgressBarValueChanged(currentTilesCount * 100 / totalTilesCount);
    }

    if(m_qmidLevel == 15)
    {
        S_FlightSimulatorBMPReader flightSimulatorBMPReader(getFileName(internalParameters.seasonVariation), parameters.verticalMirrorSourceTiles);
        S_Image image;
        bool imageCompletelyTransparent = false;
        if(flightSimulatorBMPReader.readImage())
        {
            // TODO: 32 - 24 bit convert
            image = flightSimulatorBMPReader.getImage();
            imageCompletelyTransparent = image.isImageTransparent();
            if(!image.isImageSizeMultiple())
            {
                builderThread->emitSignalAppendLogText(tr("BMP tile \"%1\" image dimensions is not multiple of 256x256.").arg(m_tileName) + ", X:" + QString::number(m_lonLeft, 'g', 25) + ", Y:" + QString::number(m_latUp, 'g', 25));
                image = S_Image();
            }
        }
        else
        {
            builderThread->emitSignalAppendLogText(tr("BMP tile \"%1\" read error: ").arg(m_tileName) + flightSimulatorBMPReader.getErrorMessage() + ".");
        }

        if(image.isNull()) // TODO Black remove
        {
            if(!parameters.passBrokenTiles)
            {
                QImage tmp_image = QImage(256, 256, QImage::Format_RGB888);
                tmp_image.fill(qRgb(255, 255, 255));

                image = S_Image(tmp_image, true, false);
            }
        }
        else if(parameters.passCompletelyTransparentTiles && imageCompletelyTransparent)
        {
            image = S_Image();
        }

        if(parameters.drawDebugLabels && !image.isNull())
        {
            QImage* imagePointer = image.getImagePointer();
            QPainter p;

            if(p.begin(imagePointer))
            {
                S_FlightSimulatorBMPReader::ImageFormat imageFormat = flightSimulatorBMPReader.getImageFormat();
                QString imageFormatString;
                switch(imageFormat)
                {
                case S_FlightSimulatorBMPReader::ImageFormat_DXT1: imageFormatString = "DXT1"; break;
                case S_FlightSimulatorBMPReader::ImageFormat_DXT3: imageFormatString = "DXT3"; break;
                case S_FlightSimulatorBMPReader::ImageFormat_DXT5: imageFormatString = "DXT5"; break;
                case S_FlightSimulatorBMPReader::ImageFormat_Indexed8: imageFormatString = "8BIT"; break;
                default: imageFormatString = "UNKNOWN"; break;
                }

                p.drawText(25, imagePointer->height() / 2 - 10, imagePointer->width() - 25, 20, Qt::AlignCenter, m_tileName + " " + imageFormatString);
                p.end();
            }
            else
                builderThread->emitSignalAppendLogText(tr("Tile \"%1\" debug painting begin error. Pass painting.").arg(m_tileName));
        }

        if(!image.isNull())
            image.setSeasonMonths(m_seasonsMonths[internalParameters.seasonVariation]);

        return image;
    }

    S_Image fourImages[4];

    int allFourImagesSizeMultiplicity = 0;
    bool allFourImagesSizeMultiplicitySame = false;

    int allFourImagesIsOpaque = -1;
    bool allFourImagesIsOpaqueSame = false;

    bool allFourImagesSeasonsMonthsIsSet = false;
    S_IntVector allFourImagesSeasonsMonths;
    bool allFourImagesSeasonsMonthsSame = false;

    bool childImageSaved = false;

    for(int i = 0; i < 4; ++i)
    {
        if(builderThread->breakConversion())
            break;

        QString childTileName = m_tileName + QString::number(i);
        if(childTiles.contains(childTileName) && childTiles[childTileName]->getContainsSeasonVariation(internalParameters.seasonVariation))
        {
            fourImages[i] = childTiles[childTileName]->getImage(builderThread, parameters, internalParameters);
            if(!fourImages[i].isNull())
            {
                int tmp_ImageSizeMultiplicity = fourImages[i].getImageSizeMultiplicity();
                if(allFourImagesSizeMultiplicity == 0)
                {
                    allFourImagesSizeMultiplicity = tmp_ImageSizeMultiplicity;
                    allFourImagesSizeMultiplicitySame = true;
                }
                else if(allFourImagesSizeMultiplicity != tmp_ImageSizeMultiplicity)
                    allFourImagesSizeMultiplicitySame = false;

                int tmp_ImageIsOpaque = (fourImages[i].isImageOpaque() ? 1 : 0);
                if(allFourImagesIsOpaque == -1)
                {
                    allFourImagesIsOpaque = tmp_ImageIsOpaque;
                    allFourImagesIsOpaqueSame = true;
                }
                else if(allFourImagesIsOpaque != tmp_ImageIsOpaque)
                    allFourImagesIsOpaqueSame = false;

                if(!allFourImagesSeasonsMonthsIsSet)
                {
                    allFourImagesSeasonsMonthsIsSet = true;
                    allFourImagesSeasonsMonths = fourImages[i].getSeasonMonths();
                    allFourImagesSeasonsMonthsSame = true;
                }
                else if(allFourImagesSeasonsMonths != fourImages[i].getSeasonMonths())
                    allFourImagesSeasonsMonthsSame = false;

            }
            else if(fourImages[i].isImageSaved())
            {
                childImageSaved = true;
            }
        }
    }

    if(builderThread->breakConversion())
        return S_Image();

    int imageSizeMultiplicity = 15 - m_qmidLevel;
    int imageSideSize = (256 << (15 - m_qmidLevel));
    bool allFourImagesOk;
    if(allFourImagesSizeMultiplicitySame)
    {
        imageSizeMultiplicity += allFourImagesSizeMultiplicity;
        imageSideSize <<= allFourImagesSizeMultiplicity;
        allFourImagesOk = true;
    }
    else
    {
        allFourImagesOk = false;
    }

    if(allFourImagesOk && allFourImagesSeasonsMonthsIsSet && !allFourImagesSeasonsMonthsSame)
        allFourImagesOk = false;

    int imageHalfSideSize = (imageSideSize >> 1);

    bool imageIsOpaque = (allFourImagesIsOpaqueSame && allFourImagesIsOpaque == 1);

//    if(imageSideSize > parameters.imageMaxSize) // TODO m_imageMaxSizeMultiplicity
    if(imageSizeMultiplicity > parameters.imageMaxSizeMultiplicity)
        allFourImagesOk = false; // Save image if big

    for(int i = 0; i < 4; ++i)
    {
        if(builderThread->breakConversion())
            break;

        if(fourImages[i].isNull())
        {
            if(parameters.singleDestinationImage && !childImageSaved)
            {
                QImage tmp_image(imageHalfSideSize, imageHalfSideSize, QImage::Format_ARGB32);
                tmp_image.fill(qRgba(0, 0, 0, 0));

                S_Image& image = fourImages[i];
                image = S_Image(tmp_image, false, true, (allFourImagesSizeMultiplicitySame ? allFourImagesSizeMultiplicity : 0));
                QString childTileName = m_tileName + QString::number(i);
                image.setSeasonMonths(builderThread->getSeasonMonths(childTileName, internalParameters.seasonVariation));

                if(!allFourImagesSeasonsMonthsIsSet)
                {
                    allFourImagesSeasonsMonthsIsSet = true;
                    allFourImagesSeasonsMonths = image.getSeasonMonths();
                }
                else if(allFourImagesSeasonsMonths != image.getSeasonMonths())
                    allFourImagesOk = false;

                imageIsOpaque = false;
            }
            else
                allFourImagesOk = false;
        }
    }

    if(builderThread->breakConversion())
        return S_Image();

    if(allFourImagesOk)
    {
        QImage image(imageSideSize, imageSideSize, (imageIsOpaque ? QImage::Format_RGB888 : QImage::Format_ARGB32));
        QPainter p;

        if(!p.begin(&image))
        {
            builderThread->emitSignalAppendLogText(tr("Tile \"%1\" painting begin error.").arg(m_tileName));
            return S_Image();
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

            p.drawImage(dx, dy, fourImages[i].getImage());

            fourImages[i] = S_Image();
        }

        p.end();

        if(builderThread->breakConversion())
            return S_Image();

        S_Image returnImage(image, imageIsOpaque, false, allFourImagesSizeMultiplicity);
        returnImage.setSeasonMonths(allFourImagesSeasonsMonths);

        return returnImage;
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
                childTiles[childTileName]->saveImage(builderThread, internalParameters, fourImages[i]);
            }
        }

        return S_Image(true); // Tile saved
    }
}

void S_FlightSimulatorTile::saveImage(S_BuilderThread* builderThread, S_FlightSimulatorTileInternalParameters& internalParameters, S_Image& image)
{
    if(builderThread->breakConversion())
        return;

    QDir dir;
    if(!dir.exists(internalParameters.destinationTileFolder))
        dir.mkpath(internalParameters.destinationTileFolder); // TODO ERR

    QString tileSeasonVariation;
    if(S_Util::SeasonsMap.keys().contains(internalParameters.seasonVariation))
        tileSeasonVariation = S_Util::getCompactMonthsString(image.getSeasonMonths());
    else if(internalParameters.seasonVariation == S_Util::SeasonVariation_LightMap)
        tileSeasonVariation = "LightMap";

    QString fileNameSuffix = S_Util::SeasonsVariationsNamesMap.key(internalParameters.seasonVariation).toUpper();

    QString baseFileName = m_tileName + "_" + fileNameSuffix;

    if(image.getImagePointer()->save(internalParameters.destinationTileFolder + baseFileName + ".tif", "TIFF", 100))
    {
        int imageSizeMultiplicity = image.getImageSizeMultiplicity();

        S_TileDescription& tileDescription = (*(internalParameters.destinationImagesMap))[imageSizeMultiplicity][baseFileName];
        tileDescription.tileName = baseFileName;
        tileDescription.ulxMap = m_lonLeft;
        tileDescription.ulyMap = m_latUp;
        tileDescription.imageSizeMultiplicity = imageSizeMultiplicity;
        tileDescription.imageIsOpaque = image.isImageOpaque();
        tileDescription.tileSeasonVariation = tileSeasonVariation;
    }
    else
        builderThread->emitSignalAppendLogText(tr("Tile \"%1\" save error.").arg(m_tileName));
}

bool S_FlightSimulatorTile::getContainsSeasonVariation(S_Util::SeasonVariation seasonVariation)
{
    return m_seasonsVariations.contains(seasonVariation);
}

void S_FlightSimulatorTile::setContainsSeasonVariation(S_Util::SeasonVariation seasonVariation)
{
    if(!m_seasonsVariations.contains(seasonVariation))
        m_seasonsVariations.append(seasonVariation);
}
