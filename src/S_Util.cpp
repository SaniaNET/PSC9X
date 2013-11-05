#include "S_Util.h"

#include <QStringList>
//#include <QDebug>

S_Util::S_Util(QObject *parent) : QObject(parent)
{
}


S_IntVector S_Util::getMonthsVector(const QString& monthsString)
{
    S_IntVector value;
    QStringList monthsStringList = monthsString.split(",");

    foreach(QString month, monthsStringList)
    {
        int monthNumber = -1;
        foreach(int key, MonthsMap.keys())
            if(QString::compare(MonthsMap[key], month.trimmed(), Qt::CaseInsensitive) == 0)
            {
                monthNumber = key;
                break;
            }
        if(monthNumber != -1)
            value.append(monthNumber);
    }

    return value;
}

QString S_Util::getMonthsString(const S_IntVector& monthsVector)
{
    QStringList monthsStringList;
    foreach(int key, monthsVector)
        if(MonthsMap.contains(key))
            monthsStringList.append(MonthsMap[key]);

    return monthsStringList.join(",");
}

QString S_Util::getCompactMonthsString(const S_IntVector& monthsVector)
{
    bool allMonthsIncluded = true;
    foreach(int key, MonthsMap.keys())
        if(!monthsVector.contains(key))
        {
            allMonthsIncluded = false;
            break;
        }

    if(allMonthsIncluded)
        return "Day";
    else
        return getMonthsString(monthsVector);
}

S_Util::SeasonVariation S_Util::getSeasonVariationByName(const QString& seasonVariation)
{
    QString seasonVariationLower = seasonVariation.toLower();

    if(SeasonsVariationsNamesMap.contains(seasonVariationLower))
        return SeasonsVariationsNamesMap[seasonVariationLower];
    else
        return SeasonVariation_Invalid;
}


QString S_Util::getMonthTranslation(const QString& monthName)
{
    return tr(m_monthsTranslationsArray[m_monthsTranslationsIndexMap[monthName]]);
}

QString S_Util::getSeasonTranslation(const QString& seasonName)
{
    return tr(m_seasonsTranslationsArray[m_seasonsTranslationsIndexMap[seasonName]]);
}


S_IntStringMap S_Util::getMonthsMap()
{
    S_IntStringMap value;

    value.insert(1, "January");
    value.insert(2, "February");
    value.insert(3, "March");
    value.insert(4, "April");
    value.insert(5, "May");
    value.insert(6, "June");
    value.insert(7, "July");
    value.insert(8, "August");
    value.insert(9, "September");
    value.insert(10, "October");
    value.insert(11, "November");
    value.insert(12, "December");

    return value;
}

S_StringIntMap S_Util::getMonthsTranslationsIndexMap()
{
    S_StringIntMap value;

    value.insert("January", 0);
    value.insert("February", 1);
    value.insert("March", 2);
    value.insert("April", 3);
    value.insert("May", 4);
    value.insert("June", 5);
    value.insert("July", 6);
    value.insert("August", 7);
    value.insert("September", 8);
    value.insert("October", 9);
    value.insert("November", 10);
    value.insert("December", 11);

    return value;
}


QMap<S_Util::SeasonVariation, QString> S_Util::getSeasonsMap()
{
    QMap<SeasonVariation, QString> value;

    value.insert(SeasonVariation_Spring, "Spring");
    value.insert(SeasonVariation_Summer, "Summer");
    value.insert(SeasonVariation_Fall, "Fall");
    value.insert(SeasonVariation_Winter, "Winter");
    value.insert(SeasonVariation_HardWinter, "HardWinter");

    return value;
}

S_StringIntMap S_Util::getSeasonsTranslationsIndexMap()
{
    S_StringIntMap value;

    value.insert("Spring", 0);
    value.insert("Summer", 1);
    value.insert("Fall", 2);
    value.insert("Winter", 3);
    value.insert("HardWinter", 4);

    return value;
}


QVector<S_Util::SeasonVariation> S_Util::getSeasonsVariations()
{
    QVector<SeasonVariation> value;

    value.append(SeasonVariation_Spring);
    value.append(SeasonVariation_Summer);
    value.append(SeasonVariation_Fall);
    value.append(SeasonVariation_Winter);
    value.append(SeasonVariation_HardWinter);
    value.append(SeasonVariation_LightMap);

    return value;
}


QMap<QString, S_Util::SeasonVariation> S_Util::getSeasonsVariationsNamesMap()
{
    QMap<QString, SeasonVariation> value;

    value.insert("sp", SeasonVariation_Spring);
    value.insert("su", SeasonVariation_Summer);
    value.insert("fa", SeasonVariation_Fall);
    value.insert("wi", SeasonVariation_Winter);
    value.insert("hw", SeasonVariation_HardWinter);
    value.insert("lm", SeasonVariation_LightMap);

    return value;
}

QMap<QString, S_Util::ResampleVersion> S_Util::getResampleVersionMap()
{
    QMap<QString, ResampleVersion> value;

    value.insert("RTM", ResampleVersion_RTM);
    value.insert("SP1A", ResampleVersion_SP1A);
    value.insert("Xpack", ResampleVersion_Xpack);

    return value;
}


const S_IntStringMap S_Util::MonthsMap = S_Util::getMonthsMap();

const char* S_Util::m_monthsTranslationsArray[] = {
    QT_TR_NOOP("January"),
    QT_TR_NOOP("February"),
    QT_TR_NOOP("March"),
    QT_TR_NOOP("April"),
    QT_TR_NOOP("May"),
    QT_TR_NOOP("June"),
    QT_TR_NOOP("July"),
    QT_TR_NOOP("August"),
    QT_TR_NOOP("September"),
    QT_TR_NOOP("October"),
    QT_TR_NOOP("November"),
    QT_TR_NOOP("December")
};

const S_StringIntMap S_Util::m_monthsTranslationsIndexMap = S_Util::getMonthsTranslationsIndexMap();


const QMap<S_Util::SeasonVariation, QString> S_Util::SeasonsMap = S_Util::getSeasonsMap();

const char* S_Util::m_seasonsTranslationsArray[] = {
    QT_TR_NOOP("Spring"),
    QT_TR_NOOP("Summer"),
    QT_TR_NOOP("Fall"),
    QT_TR_NOOP("Winter"),
    QT_TR_NOOP("Hard winter")
};

const S_StringIntMap S_Util::m_seasonsTranslationsIndexMap = S_Util::getSeasonsTranslationsIndexMap();


const QVector<S_Util::SeasonVariation> S_Util::SeasonsVariations = S_Util::getSeasonsVariations();

const QMap<QString, S_Util::SeasonVariation> S_Util::SeasonsVariationsNamesMap = S_Util::getSeasonsVariationsNamesMap();

const QMap<QString, S_Util::ResampleVersion> S_Util::ResampleVersionMap = S_Util::getResampleVersionMap();
