#ifndef STROMA_H
#define STROMA_H

#include <QMainWindow>

namespace Ui {
    class Stroma;
}

class Stroma : public QMainWindow
{
    Q_OBJECT

public:
    explicit Stroma(QWidget *parent = 0);
    ~Stroma();

private:
    Ui::Stroma *ui;
};

#endif // STROMA_H
