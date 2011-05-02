#include "S_DestinationImagesBuilder.h"

S_DestinationImagesBuilder::S_DestinationImagesBuilder(S_FlightSimulatorTileMap* dstTilesMap, QString destinationFolder, int compressionQuality, bool singleDestinationImage, QObject *parent) :
    QThread(parent)
{
    m_dstTilesMap = dstTilesMap;
    m_destinationFolder = destinationFolder;
    m_compressionQuality = compressionQuality;
    m_singleDestinationImage = singleDestinationImage;
}

void S_DestinationImagesBuilder::run()
{

}
