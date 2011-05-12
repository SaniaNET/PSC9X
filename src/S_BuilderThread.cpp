#include "S_BuilderThread.h"
#include <QDir>
#include "S_FormMain.h"
#include <QTextStream>
#include <QStringList>
//#include <QDebug>
#include <QTime>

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

    m_mainFormMutex = mainForm->getMainFormMutex();
    m_breakConversionPointer = mainForm->getBreakConversionPointer();
}

void S_BuilderThread::run()
{
    QDir sourceDir(m_sourceFolder);
    if(!sourceDir.exists())
        return; // TODO

    emit appendLogText(tr("Conversion started") + ": " + QTime::currentTime().toString());

    m_totalTilesCount = 0;

    emit progressBarValueChanged(0);
    emit progressTextChanged(tr("Step 1 of 2. Source folder scanning..."));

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
    QFileInfoList list = sourceDir.entryInfoList();
    qint64 listSize = list.size();
    for(qint64 i = 0; i < listSize; ++i)
    {
        if(breakConversion())
            break;

        emit progressBarValueChanged((i + 1) * 100 / listSize);

        QFileInfo fileInfo = list[i];
        if(fileInfo.isDir())
            continue;

        QString fileName = fileInfo.fileName();

        bool excludeThisTile = false;
        foreach(QString excludeTile, excludeTilesList)
            if(fileName.startsWith(excludeTile))
            {
                excludeThisTile = true;
                break;
            }

        if(excludeThisTile)
            continue;

        // Only Summer
        if(fileName.right(6).toUpper() != "SU.BMP" || fileName.length() != 21)
            continue;

        QString tileName = fileName.left(15);

        S_FlightSimulatorTile* tile = new S_FlightSimulatorTile(tileName);
        m_totalTilesCount++;
        tile->setFileName(fileInfo.absoluteFilePath());

        m_srcTilesMap->insert(tileName, tile);
    }

    if(breakConversion())
    {
        foreach(S_FlightSimulatorTile *tile, *m_srcTilesMap) delete tile;
        m_srcTilesMap->clear();
        progressReset();
        return;
    }

    // 2. Build tiles tree
    int bglLodTileNameLength = m_bglQmidLevel;
    foreach(S_FlightSimulatorTile *tile, *m_srcTilesMap)
    {
        QString lodTileName = tile->getTileName().left(bglLodTileNameLength);
        S_FlightSimulatorTile *tmpTile;
        if (m_dstTilesMap->contains(lodTileName))
        {
            tmpTile = m_dstTilesMap->value(lodTileName);
        }
        else
        {
            tmpTile = new S_FlightSimulatorTile(lodTileName);
            m_totalTilesCount++;
            m_dstTilesMap->insert(lodTileName, tmpTile);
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
                S_FlightSimulatorTile *tmpTileNew;
                tmpTileNew = new S_FlightSimulatorTile(lodTileName);
                m_totalTilesCount++;
                tmpTile->childTiles.insert(lodTileName, tmpTileNew);
                tmpTile = tmpTileNew;
            }
        }

        tmpTile->childTiles.insert(tile->getTileName(), tile);
    }

    if(breakConversion())
    {
        progressReset();
        return;
    }

    // 3. Build images
    m_currentTilesCount = 0;
    emit progressBarValueChanged(0);
    emit progressTextChanged(tr("Step 2 of 2. Build images..."));

    foreach(S_FlightSimulatorTile *tile, *m_dstTilesMap)
    {
        if(breakConversion())
            break;

        S_FlightSimulatorTileParameters parameters;
        parameters.destinationFolder = m_destinationFolder;
        parameters.compressionQuality = m_compressionQuality;
        parameters.singleDestinationImage = m_singleDestinationImage;
        parameters.passCompletelyTransparentTiles = m_passCompletelyTransparentTiles;
        parameters.passBrokenTiles = m_passBrokenTiles;
        parameters.imageMaxSize = (256 << m_imageMaxSizeMultiplicity);
        parameters.drawDebugLabels = m_drawDebugLabels;

        if(tile->saveDestinationTile(this, parameters))
        {
            emit appendLogText(tr("Tile \"%1\" saved.").arg(tile->getTileName()));
        }
    }

    if(breakConversion())
    {
        progressReset();
        return;
    }

    emit appendLogText(tr("Conversion complete") + ": " + QTime::currentTime().toString());
    emit progressBarValueChanged(0);
    emit progressTextChanged("");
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

void S_BuilderThread::emitSignalAppendLogText(QString logText)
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
