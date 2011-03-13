#include "stroma.h"
#include "ui_stroma.h"

QSettings iPersistentStore("Project Iris", "Stroma");

Stroma::Stroma(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Stroma),

    iOFonoDaemonPath("")
{
    ui->setupUi(this);

    ui->OutputSink->append("Stroma has started...");

    ui->DeviceList->addItem("No devices found");

    iOFonoProcess = new QProcess(this);

    connect(iOFonoProcess, SIGNAL(readyReadStandardError()), this, SLOT (appendText()));
    connect(iOFonoProcess, SIGNAL(readyReadStandardOutput()), this, SLOT(appendText()));

    iOFonoDaemonPath = ReadSetting("OFono/Path", "").toString();
    ui->OFExecPathInfo->setText(iOFonoDaemonPath);

    if (ui->OFExecPathInfo->text().length() == 0) {
        ui->OutputSink->append("The default ofonod path has not been configured.");
    }

    else {
        ui->OutputSink->append("Using ofonod binary in path: " + iOFonoDaemonPath);
    }
}

Stroma::~Stroma()
{
    StopOFInstance();
    delete ui;
}

void Stroma::StartOFInstance(QString aExecutablePath, QString aArguments) {
    iOFonoProcess->setProcessChannelMode(QProcess::ForwardedChannels);
    iOFonoProcess->startDetached(aExecutablePath + " " + aArguments);
}

void Stroma::StopOFInstance() {
    QProcess ofTerminator;

    ofTerminator.startDetached("killall ofonod");
}

void Stroma::on_OFBrowse_clicked()
{
    QFileDialog *ofBrowser = new QFileDialog();

    iOFonoDaemonPath = ofBrowser->getOpenFileName();

    ui->OFExecPathInfo->setText(iOFonoDaemonPath);

    ui->OutputSink->append("Using ofonod binary in path: " + iOFonoDaemonPath);

    WriteSetting("OFono", "Path", iOFonoDaemonPath);
}

void Stroma::on_OFLaunchButton_clicked()
{
    ui->OutputSink->append("Attempting to start ofonod in Debugging Mode...");
    StartOFInstance(iOFonoDaemonPath, "-dn");
}

void Stroma::on_OFStopButton_clicked()
{
    ui->OutputSink->append("Attempting to stop the running ofonod instance...");
    StopOFInstance();
}

void Stroma::appendText() {
    ui->OutputSink->append(iOFonoProcess->readAll());
}

QVariant Stroma::ReadSetting(QString aUnifiedKey, QVariant aDefaultValue) {
    return iPersistentStore.value(aUnifiedKey, aDefaultValue);

    qDebug() << "Read: " << iPersistentStore.value(aUnifiedKey, "").toString();
}

void Stroma::WriteSetting(QString aSubsystem, QString aKeyName, QString aKeyValue) {
    QString unifiedKey = aSubsystem + "/" + aKeyName;
    iPersistentStore.setValue(unifiedKey, aKeyValue);

    qDebug() << "Stored: " << iPersistentStore.applicationName() << unifiedKey + ", " + aKeyValue;
}

/* Overload WriteSetting() to support storage of boolean values */

void Stroma::WriteSetting(QString aSubsystem, QString aKeyName, bool aKeyValue) {
    QString unifiedKey = aSubsystem + "/" + aKeyName;
    iPersistentStore.setValue(unifiedKey, aKeyValue);

    qDebug() << "Stored: " << iPersistentStore.applicationName() << unifiedKey + ", " + QString::number(aKeyValue);
}


void Stroma::on_OFExecPathInfo_textEdited(QString )
{
    iOFonoDaemonPath = ui->OFExecPathInfo->text();
    WriteSetting("OFono", "Path", iOFonoDaemonPath);
}
