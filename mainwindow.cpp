#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "workerthread.h"

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->overwriteRadioButton->setChecked(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_selectFilesButton_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this);
    ui->inputFilesEdit->setText(dir);
}


void MainWindow::on_selectPathButton_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this);
    ui->resultFilesPathEdit->setText(dir);
}


void MainWindow::on_processFileButton_clicked()
{
    QString action("Overwrite");
    if (ui->modificationRadioButton->isChecked()) {
        action = "Modification";
    }
    WorkerThread* thread = new WorkerThread(ui->inputFilesEdit->text(),
                        ui->maskInputFilesEdit->text(),
                        ui->deleteInputFilesCheckBox->isChecked(),
                        ui->resultFilesPathEdit->text(),
                        action,
                        ui->timerCheckBox->isChecked(),
                        ui->periodEdit->text(),
                        ui->xorValueEdit->text(),
                        this);
    connect(thread, &WorkerThread::finished, thread, &QObject::deleteLater);
    thread->start();
}

