#ifndef S_SIGNALMAPPEROBJECT_H
#define S_SIGNALMAPPEROBJECT_H

#include <QObject>

#include <QString>
#include "S_Util.h"

class S_SignalMapperObject : public QObject
{
    Q_OBJECT
public:
    explicit S_SignalMapperObject(QObject *parent = 0);

    QString Month;
    S_Util::SeasonVariation Season;

signals:

public slots:

};

#endif // S_SIGNALMAPPEROBJECT_H
