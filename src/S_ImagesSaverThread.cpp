#include "S_ImagesSaverThread.h"

#include "S_BuilderThread.h"

S_ImagesSaverThread::S_ImagesSaverThread(QObject* parent, S_FlightSimulatorTile* dstTile) :
    QThread(parent)
{
    m_dstTile = dstTile;

    m_builderThread = (S_BuilderThread*)(parent);
}

void S_ImagesSaverThread::run()
{

}
