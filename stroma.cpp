#include "stroma.h"
#include "ui_stroma.h"

Stroma::Stroma(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Stroma),

    iOFonoDaemonPath("")
{
    ui->setupUi(this);

    ui->OutputSink->append("Stroma has started...");

    ui->DeviceList->addItem("No devices found");
}

Stroma::~Stroma()
{
    StopOFInstance();
    delete ui;
}

void Stroma::StartOFInstance(QString aExecutablePath, QString aArguments) {
    iOFonoProcess.setProcessChannelMode(QProcess::MergedChannels);
    iOFonoProcess.startDetached(aExecutablePath + " " + aArguments);

    QString processData(iOFonoProcess.readAll());
    ui->OutputSink->append(processData);
    qApp->processEvents();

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
