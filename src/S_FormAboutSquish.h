#ifndef S_FORMABOUTSQUISH_H
#define S_FORMABOUTSQUISH_H

#include <QDialog>

namespace Ui {
    class S_FormAboutSquish;
}

class S_FormAboutSquish : public QDialog
{
    Q_OBJECT

public:
    explicit S_FormAboutSquish(QWidget *parent = 0);
    ~S_FormAboutSquish();

private:
    Ui::S_FormAboutSquish *ui;
};

#endif // S_FORMABOUTSQUISH_H
