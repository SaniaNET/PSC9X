#ifndef S_UTIL_H
#define S_UTIL_H

#include <QObject>

#include <QString>
#include <QMap>
#include <QVector>

typedef QMap<int, QString> S_IntStringMap;

typedef QMap<QString, int> S_StringIntMap;

typedef QVector<int> S_IntVector;

typedef QVector<QString> S_StringVector;

class S_Util : public QObject
{
    Q_OBJECT
public:
    enum SeasonVariation {
        SeasonVariation_Invalid,
        SeasonVariation_Spring,
        SeasonVariation_Summer,
        SeasonVariation_Fall,
        SeasonVariation_Winter,
        SeasonVariation_HardWinter,
        SeasonVariation_LightMap
    };

    enum ResampleVersion {
        ResampleVersion_Invalid,
        ResampleVersion_RTM,
        ResampleVersion_SP1A,
        ResampleVersion_Xpack
    };

    explicit S_Util(QObject *parent = 0);

    static const S_IntStringMap MonthsMap;

    static const QMap<SeasonVariation, QString> SeasonsMap;

    static const QVector<SeasonVariation> SeasonsVariations;

    static const QMap<QString, SeasonVariation> SeasonsVariationsNamesMap;

    static const QMap<QString, ResampleVersion> ResampleVersionMap;

    static S_IntVector getMonthsVector(const QString& monthsString);
    static QString getMonthsString(const S_IntVector& monthsVector);
    static QString getCompactMonthsString(const S_IntVector& monthsVector);

    static QString getMonthTranslation(const QString& monthsString);
    static QString getSeasonTranslation(const QString& seasonName);

    static SeasonVariation getSeasonVariationByName(const QString& seasonVariation);

private:
    static const char* m_monthsTranslationsArray[];
    static const S_StringIntMap m_monthsTranslationsIndexMap;
    static const char* m_seasonsTranslationsArray[];
    static const S_StringIntMap m_seasonsTranslationsIndexMap;

    static S_IntStringMap getMonthsMap();
    static S_StringIntMap getMonthsTranslationsIndexMap();

    static QMap<SeasonVariation, QString> getSeasonsMap();
    static S_StringIntMap getSeasonsTranslationsIndexMap();

    static QVector<SeasonVariation> getSeasonsVariations();

    static QMap<QString, SeasonVariation> getSeasonsVariationsNamesMap();

    static QMap<QString, ResampleVersion> getResampleVersionMap();

signals:

public slots:

};

typedef QMap<S_Util::SeasonVariation, S_IntVector> S_SeasonVariationIntVectorMap;

typedef QMap<S_Util::SeasonVariation, QString> S_SeasonVariationStringMap;

typedef QVector<S_Util::SeasonVariation> S_SeasonVariationVector;

#endif // S_UTIL_H
