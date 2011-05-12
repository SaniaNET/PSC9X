#ifndef S_FORMOPTIONS_H
#define S_FORMOPTIONS_H

#include <QDialog>

namespace Ui {
    class S_FormOptions;
}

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

public slots:
    void accept();
private slots:
    void on_imageMaxSizeMultiplicityMinusToolButton_clicked();
    void on_imageMaxSizeMultiplicityPlusToolButton_clicked();
    void on_excludeTilesListFileToolButton_clicked();
};

#endif // S_FORMOPTIONS_H
