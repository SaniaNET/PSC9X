#include "S_BuilderThread.h"
#include <QDir>
#include "S_FormMain.h"
#include <QTextStream>
#include <QStringList>
//#include <QDebug>
#include <QTime>
#include <QRegExp>
#include <QList>

S_BuilderThread::S_BuilderThread(QObject* parent, S_FlightSimulatorTileMap* srcTilesMap, S_FlightSimulatorTileMap* dstTilesMap) :
    QThread(parent)
{
    S_FormMain* mainForm = (S_FormMain*)(parent);

    m_srcTilesMap = srcTilesMap;
    m_dstTilesMap = dstTilesMap;

    m_sourceFolder = mainForm->getSourceFolder().trimmed();
    if(m_sourceFolder.right(1) != QDir::separator())
        m_sourceFolder += QDir::separator();
    m_destinationFolder = mainForm->getDestinationFolder().trimmed();
    if(m_destinationFolder.right(1) != QDir::separator())
        m_destinationFolder += QDir::separator();
    m_bglQmidLevel = mainForm->getBglQmidLevel();
    m_compressionQuality = mainForm->getCompressionQuality();
    m_singleDestinationImage = mainForm->getSingleDestinationImage();
    m_passCompletelyTransparentTiles = mainForm->getPassCompletelyTransparentTiles();
    m_passBrokenTiles = mainForm->getPassBrokenTiles();
    m_verticalMirrorSourceTiles = mainForm->getVerticalMirrorSourceTiles();
    m_imageMaxSizeMultiplicity = mainForm->getImageMaxSizeMultiplicity();
    m_drawDebugLabels = mainForm->getDrawDebugLabels();
    m_excludeTilesListFile = mainForm->getExcludeTilesListFile();

    m_resampleDestinationFiles = mainForm->getResampleDestinationFiles();

    foreach(S_Util::SeasonVariation season, S_Util::SeasonsMap.keys())
        m_seasonsMonths[season] = mainForm->getSeasonMonths(season);

    m_mainFormMutex = mainForm->getMainFormMutex();
    m_breakConversionPointer = mainForm->getBreakConversionPointer();
}

S_BuilderThread::~S_BuilderThread()
{
//    wait();
}

void S_BuilderThread::run()
{
    QDir sourceDir(m_sourceFolder);
    if(!sourceDir.exists())
        return; // TODO

    emit appendLogText(tr("Conversion started") + ": " + QTime::currentTime().toString());

    m_totalTilesCount = 0;

    emit progressBarValueChanged(0);
    emit progressTextChanged(tr("Step %1 of %2. Source folder scanning...").arg(1).arg(m_resampleDestinationFiles?3:2));

    // 0. Read excludes
    QStringList excludeTilesList;
    if(!m_excludeTilesListFile.isEmpty()) // TODO
    {
        QFile excludeTilesListFile(m_excludeTilesListFile);
        if (excludeTilesListFile.open(QIODevice::ReadOnly))
        {
            QTextStream excludeTilesListStream(&excludeTilesListFile);

            QString line;
            do {
                line = excludeTilesListStream.readLine();
                if(!line.isEmpty())
                    excludeTilesList.append(line);
            } while (!line.isNull());
        }
    }

    // 1. Scan images
    { // Block
        QFileInfoList list = sourceDir.entryInfoList();
        qint64 listSize = list.size();
        // Match QRegExp
        QRegExp fileNameRegExp("^(00|01|02|03|10|12)[0123]{13}(sp|su|fa|wi|hw|lm)\\.bmp$", Qt::CaseInsensitive);
        S_Util::SeasonVariation seasonVariation;
        QString fileName;
        bool excludeThisTile;
        S_FlightSimulatorTile* tile;
        S_SeasonVariationVector skipSeasons;
        S_SeasonVariationVector processSeasons;
        QList<S_Util::SeasonVariation> seasonsList = S_Util::SeasonsMap.keys();
        foreach(S_Util::SeasonVariation season, seasonsList)
            if(!m_seasonsMonths[season].isEmpty())
                processSeasons.append(season);
        processSeasons.append(S_Util::SeasonVariation_LightMap);
        for(qint64 i = 0; i < listSize; ++i)
        {
            if(breakConversion())
                break;

            emit progressBarValueChanged((i + 1) * 100 / listSize);

            QFileInfo& fileInfo = list[i];
            if(fileInfo.isDir())
                continue;

            fileName = fileInfo.fileName();

            excludeThisTile = false;
            foreach(QString excludeTile, excludeTilesList)
                if(fileName.startsWith(excludeTile))
                {
                    excludeThisTile = true;
                    break;
                }

            if(excludeThisTile)
                continue;

            if(!fileNameRegExp.exactMatch(fileName))
                continue;

            seasonVariation = S_Util::getSeasonVariationByName(fileName.mid(15, 2));

            if(!processSeasons.contains(seasonVariation))
            {
                if(!skipSeasons.contains(seasonVariation))
                {
                    skipSeasons.append(seasonVariation);
                    emit appendLogText(tr("Months for season \"%1\" is not selected. Season is passed.").arg(S_Util::getSeasonTranslation(S_Util::SeasonsMap[seasonVariation])));
                }
                continue;
            }

            QString tileName = fileName.left(15);

            if(m_srcTilesMap->contains(tileName))
                tile = (*m_srcTilesMap)[tileName];
            else
            {
                tile = new S_FlightSimulatorTile(tileName);
                m_srcTilesMap->insert(tileName, tile);
            }

            m_totalTilesCount++;

            tile->setFileName(fileInfo.absoluteFilePath(), seasonVariation);

            if(S_Util::SeasonsMap.keys().contains(seasonVariation)) // Only seasons
                tile->calculateSeasonMonths(this, seasonVariation);
        }
    }

    if(breakConversion())
    {
        foreach(S_FlightSimulatorTile *tile, *m_srcTilesMap) delete tile;
        m_srcTilesMap->clear();
        progressReset();
        return;
    }

    // 2. Build tiles tree
    { // Block
        int bglLodTileNameLength = m_bglQmidLevel;

        S_FlightSimulatorTile *tmpTile;
        QString lodTileName;
        S_FlightSimulatorTile *tmpTileNew;

        S_SeasonVariationVector tileSeasonsVariations;

        foreach(S_FlightSimulatorTile *tile, *m_srcTilesMap)
        {
            tileSeasonsVariations.clear();
            foreach(S_Util::SeasonVariation key, S_Util::SeasonsVariations)
                if(tile->getContainsSeasonVariation(key))
                    tileSeasonsVariations.append(key);

            lodTileName = tile->getTileName().left(bglLodTileNameLength);
            if (m_dstTilesMap->contains(lodTileName))
            {
                tmpTile = m_dstTilesMap->value(lodTileName);
            }
            else
            {
                tmpTile = new S_FlightSimulatorTile(lodTileName);
                m_dstTilesMap->insert(lodTileName, tmpTile);
            }

            foreach(S_Util::SeasonVariation key, tileSeasonsVariations)
                if(!tmpTile->getContainsSeasonVariation(key))
                {
                    m_totalTilesCount++;
                    tmpTile->setContainsSeasonVariation(key);
                }

            for(int i = bglLodTileNameLength + 1; i < 15; ++i)
            {
                lodTileName = tile->getTileName().left(i);

                if (tmpTile->childTiles.contains(lodTileName))
                {
                    tmpTile = tmpTile->childTiles.value(lodTileName);
                }
                else
                {
                    tmpTileNew = new S_FlightSimulatorTile(lodTileName);
                    tmpTile->childTiles.insert(lodTileName, tmpTileNew);
                    tmpTile = tmpTileNew;
                }

                foreach(S_Util::SeasonVariation key, tileSeasonsVariations)
                    if(!tmpTile->getContainsSeasonVariation(key))
                    {
                        m_totalTilesCount++;
                        tmpTile->setContainsSeasonVariation(key);
                    }
            }

            tmpTile->childTiles.insert(tile->getTileName(), tile);
        }
    }

    if(breakConversion())
    {
        progressReset();
        return;
    }

    S_StringVector infFileNames;

    // 3. Build images
    { // Block
        m_currentTilesCount = 0;
        emit progressBarValueChanged(0);
        emit progressTextChanged(tr("Step %1 of %2. Build images...").arg(2).arg(m_resampleDestinationFiles?3:2));

        S_FlightSimulatorTileParameters parameters;
        foreach(S_FlightSimulatorTile *tile, *m_dstTilesMap)
        {
            if(breakConversion())
                break;

            parameters.destinationFolder = m_destinationFolder;
            parameters.compressionQuality = m_compressionQuality;
            parameters.singleDestinationImage = m_singleDestinationImage;
            parameters.passCompletelyTransparentTiles = m_passCompletelyTransparentTiles;
            parameters.passBrokenTiles = m_passBrokenTiles;
//            parameters.imageMaxSize = (256 << m_imageMaxSizeMultiplicity);
            parameters.imageMaxSizeMultiplicity = m_imageMaxSizeMultiplicity;
            parameters.drawDebugLabels = m_drawDebugLabels;
            parameters.verticalMirrorSourceTiles = m_verticalMirrorSourceTiles;

            if(tile->saveDestinationTile(this, parameters, infFileNames))
            {
                emit appendLogText(tr("Tile \"%1\" saved.").arg(tile->getTileName()));
            }
        }
    }

    if(breakConversion())
    {
        progressReset();
        return;
    }

    emit appendLogText(tr("Conversion completed") + ": " + QTime::currentTime().toString());
    emit progressBarValueChanged(0);
    emit progressTextChanged("");

    emit conversionCompleted(infFileNames);
}

int S_BuilderThread::getTotalTilesCount()
{
    return m_totalTilesCount;
}

int S_BuilderThread::getCurrentTilesCount()
{
    return m_currentTilesCount;
}

void S_BuilderThread::setCurrentTilesCount(int currentTilesCount)
{
    m_currentTilesCount = currentTilesCount;
}

void S_BuilderThread::emitSignalProgressBarValueChanged(int value)
{
    emit progressBarValueChanged(value);
}

void S_BuilderThread::emitSignalAppendLogText(const QString& logText)
{
    emit appendLogText(logText);
}

bool S_BuilderThread::breakConversion()
{
    bool result;
    m_mainFormMutex->lock();
    result = *m_breakConversionPointer;
    m_mainFormMutex->unlock();
    return result;
}

void S_BuilderThread::progressReset()
{
    emit appendLogText(tr("Break."));
    emit progressBarValueChanged(0);
    emit progressTextChanged("");
}

S_IntVector S_BuilderThread::getSeasonMonths(QString& tileName, S_Util::SeasonVariation season)
{
    { QString pass = tileName; pass = ""; } // pass tileName
    return m_seasonsMonths[season];
}
