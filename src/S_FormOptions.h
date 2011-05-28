#ifndef S_FORMOPTIONS_H
#define S_FORMOPTIONS_H

#include <QDialog>
#include <QMap>
#include "S_Util.h"
#include <QCheckBox>
#include <QSignalMapper>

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

    int m_imageMaxSizeMultiplicity;
    void showImageMaxSize();

    QSignalMapper *m_signalMapper;
    QMap<QString, S_SeasonVariationCheckBoxMap> m_checkBoxesMaps;

public slots:
    void accept();

private slots:
    void on_imageMaxSizeMultiplicityMinusToolButton_clicked();
    void on_imageMaxSizeMultiplicityPlusToolButton_clicked();
    void on_excludeTilesListFileToolButton_clicked();

    void seasonsMonthsCheckBoxClicked(QObject* object);
};

#endif // S_FORMOPTIONS_H
