#ifndef S_FORMABOUT_H
#define S_FORMABOUT_H

#include <QDialog>

namespace Ui {
    class S_FormAbout;
}

class S_FormAbout : public QDialog
{
    Q_OBJECT

public:
    explicit S_FormAbout(QWidget *parent = 0);
    ~S_FormAbout();

private:
    Ui::S_FormAbout *ui;
};

#endif // S_FORMABOUT_H
