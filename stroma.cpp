#include "stroma.h"
#include "ui_stroma.h"

Stroma::Stroma(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::Stroma),

    iOFonoDaemonPath(""),
    iOFonoProcess()
{
    ui->setupUi(this);

    ui->OutputSink->append("Stroma has started...");

    ui->DeviceList->addItem("No devices found");
}

Stroma::~Stroma()
{
    delete ui;
}

void Stroma::StartOFInstance(QString aExecutablePath, QString aArguments) {
    iOFonoProcess.execute(aExecutablePath, aArguments);

}

void Stroma::StopOFInstance() {
    iOFonoProcess.kill();
}

void Stroma::on_OFBrowse_clicked()
{
    QFileDialog *ofBrowser = new QFileDialog();

    iOFonoDaemonPath = ofBrowser->getOpenFileName();

    ui->OFExecPathInfo->setText(iOFonoDaemonPath);

    ui->OutputSink->append("Using ofonod binary in path: " + iOFonoDaemonPath);
}
