#ifndef S_IMAGESSAVERTHREAD_H
#define S_IMAGESSAVERTHREAD_H

#include <QThread>
#include "S_FlightSimulatorTile.h"
#include <QString>

class S_BuilderThread;

class S_ImagesSaverThread : public QThread
{
    Q_OBJECT
public:
    explicit S_ImagesSaverThread(QObject* parent, S_FlightSimulatorTile* dstTile);
    void run();

signals:

public slots:

private:
    S_BuilderThread* m_builderThread;
    S_FlightSimulatorTile* m_dstTile;

    QString m_sourceFolder;
    QString m_destinationFolder;
    int m_bglLod;
    int m_compressionQuality;
    bool m_singleDestinationImage;

};

#endif // S_IMAGESSAVERTHREAD_H
