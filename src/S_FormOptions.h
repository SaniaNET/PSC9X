#ifndef S_FORMOPTIONS_H
#define S_FORMOPTIONS_H

#include <QDialog>
#include <QMap>
#include "S_Util.h"
#include <QCheckBox>
#include <QSignalMapper>
#include <QLabel>

namespace Ui {
    class S_FormOptions;
}

typedef QMap<S_Util::SeasonVariation, QCheckBox*> S_SeasonVariationCheckBoxMap;

class S_FormOptions : public QDialog
{
    Q_OBJECT

public:
    explicit S_FormOptions(QWidget *parent = 0);
    ~S_FormOptions();

private:
    Ui::S_FormOptions *ui;

    void changeEvent(QEvent* event);

    void retranslateUi();

    int m_imageMaxSizeMultiplicity;
    void showImageMaxSize();

    QSignalMapper *m_signalMapper;
    QMap<QString, S_SeasonVariationCheckBoxMap> m_checkBoxesMaps;

    void uiChangeVisible();

    QLabel* headerMonth;
    QLabel* headerSeason;
    QMap<S_Util::SeasonVariation, QLabel*> headerSeasonsMap;
    QMap<int, QLabel*> headerMonthsMap;

public slots:
    void accept();

private slots:
    void on_imageMaxSizeMultiplicityMinusToolButton_clicked();
    void on_imageMaxSizeMultiplicityPlusToolButton_clicked();
    void on_excludeTilesListFileToolButton_clicked();

    void seasonsMonthsCheckBoxClicked(QObject* object);
    void on_resampleDestinationFilesCheckBox_clicked();
//    void on_pushButtonR_clicked();
//    void on_pushButtonE_clicked();
};

#endif // S_FORMOPTIONS_H
