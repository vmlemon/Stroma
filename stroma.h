#ifndef STROMA_H
#define STROMA_H

#include <QMainWindow>
#include <QFileDialog>
#include <QString>
#include <QProcess>
#include <QtDBus>
#include <QSettings>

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

    QVariant ReadSetting(QString aUnifiedKey, QVariant aDefaultValue);
    void WriteSetting(QString aSubsystem, QString aKeyName, QString aKeyValue);
    void WriteSetting(QString aSubsystem, QString aKeyName, bool aKeyValue);

private slots:
    void on_OFBrowse_clicked();

    void on_OFLaunchButton_clicked();

    void on_OFStopButton_clicked();

    void appendText();

    void on_OFExecPathInfo_textEdited(QString );

private:
    Ui::Stroma *ui;
    QString iOFonoDaemonPath;
    QProcess *iOFonoProcess;
};

#endif // STROMA_H
