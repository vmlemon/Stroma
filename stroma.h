#ifndef STROMA_H
#define STROMA_H

#include <QMainWindow>
#include <QFileDialog>
#include <QString>

namespace Ui {
    class Stroma;
}

class Stroma : public QMainWindow
{
    Q_OBJECT

public:
    explicit Stroma(QWidget *parent = 0);
    ~Stroma();

private slots:
    void on_OFBrowse_clicked();

private:
    Ui::Stroma *ui;
    QString iOFonoDaemonPath;
};

#endif // STROMA_H
