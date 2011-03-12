#ifndef STROMA_H
#define STROMA_H

#include <QMainWindow>
#include <QFileDialog>
#include <QString>
#include <QProcess>
#include <QtDBus>

namespace Ui {
    class Stroma;
}

class Stroma : public QMainWindow
{
    Q_OBJECT

public:
    explicit Stroma(QWidget *parent = 0);
    ~Stroma();
    void StartOFInstance(QString aExecutablePath, QString aArguments);
    void StopOFInstance();

private slots:
    void on_OFBrowse_clicked();

    void on_OFLaunchButton_clicked();

    void on_OFStopButton_clicked();

    void appendText();

private:
    Ui::Stroma *ui;
    QString iOFonoDaemonPath;
    QProcess *iOFonoProcess;
};

#endif // STROMA_H
