#include <QtGui/QApplication>
#include "S_FormMain.h"

//#include <QStyle>
//#include <QStyleFactory>

#include <QLocale>
#include <QLibraryInfo>
#include <QTranslator>
#include <QString>

//#include <QDebug>
//#include "S_Util.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QString locale = QLocale::system().name();

    QString appTranslationsPath = QCoreApplication::applicationDirPath() + QLatin1String("/translations");
    QString qtTranslationsPath = QLibraryInfo::location(QLibraryInfo::TranslationsPath);

    QTranslator qtTranslator;
    if(qtTranslator.load(QLatin1String("qt_") + locale, qtTranslationsPath) || qtTranslator.load(QLatin1String("qt_") + locale, appTranslationsPath))
            app.installTranslator(&qtTranslator);

    QTranslator appTranslator;
    if(appTranslator.load(QLatin1String("PSC9X_") + locale, appTranslationsPath))
            app.installTranslator(&appTranslator);

//    qDebug() << QApplication::translate("S_Util", S_Util::SeasonsTranslationsMap["Fall"].toLatin1 ().data (), 0, QApplication::UnicodeUTF8);
//    qDebug(a.style()->metaObject()->className());
//    qDebug(QStyleFactory::keys().join(", ").toLatin1().data());

    S_FormMain formMain(&app);
    formMain.show();

    return app.exec();
}
