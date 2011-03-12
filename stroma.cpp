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

    iOFonoProcess = new QProcess(this);

    connect(iOFonoProcess, SIGNAL(readyReadStandardError()), this, SLOT (appendText()));
    connect(iOFonoProcess, SIGNAL(readyReadStandardOutput()), this, SLOT(appendText()));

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
