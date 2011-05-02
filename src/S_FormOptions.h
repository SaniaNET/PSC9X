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

    bool m_singleDestinationImage;
    bool m_passCompletelyTransparentTiles;
    bool m_passBrokenTiles;
    bool m_verticalMirrorSourceTiles;

public slots:
    void accept();
};

#endif // S_FORMOPTIONS_H
