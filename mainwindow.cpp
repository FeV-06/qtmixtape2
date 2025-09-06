#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QStandardPaths>
#include <QHeaderView>
#include <QStatusBar>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), maker(new MixtapeMaker(this)) {

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    
    tableSongs = new QTableWidget(0, 3, this);
    tableSongs->setHorizontalHeaderLabels({"YouTube URL", "Start Time", "End Time"});
    tableSongs->horizontalHeader()->setStretchLastSection(true);

    
    btnAdd = new QPushButton("Add Song", this);
    btnMake = new QPushButton("Make Mixtape", this);

    
    outputPathEdit = new QLineEdit(this);
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation)
                          + "/mixtape_final.mp3";
    outputPathEdit->setText(defaultPath);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(btnAdd);
    btnLayout->addWidget(btnMake);

    mainLayout->addWidget(tableSongs);
    mainLayout->addWidget(outputPathEdit);
    mainLayout->addLayout(btnLayout);

    setCentralWidget(central);

    
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addSongRow);
    connect(btnMake, &QPushButton::clicked, this, &MainWindow::makeMixtape);
    connect(maker, &MixtapeMaker::progressMessage, this, &MainWindow::handleProgress);
    connect(maker, &MixtapeMaker::errorMessage, this, &MainWindow::handleError);
    connect(maker, &MixtapeMaker::finished, this, &MainWindow::handleFinished);

    setWindowTitle("Mixtape Maker");
    resize(700, 400);
}

MainWindow::~MainWindow() {}

void MainWindow::addSongRow() {
    int row = tableSongs->rowCount();
    tableSongs->insertRow(row);

    tableSongs->setItem(row, 0, new QTableWidgetItem("https://www.youtube.com/..."));
    tableSongs->setItem(row, 1, new QTableWidgetItem("00:00"));
    tableSongs->setItem(row, 2, new QTableWidgetItem("00:30"));
}

void MainWindow::makeMixtape() {
    maker->clearSegments();

    for (int row = 0; row < tableSongs->rowCount(); ++row) {
        QString url   = tableSongs->item(row, 0) ? tableSongs->item(row, 0)->text() : "";
        QString start = tableSongs->item(row, 1) ? tableSongs->item(row, 1)->text() : "";
        QString end   = tableSongs->item(row, 2) ? tableSongs->item(row, 2)->text() : "";

        if (!url.isEmpty())
            maker->addSegment(url, start, end);
    }

    QString outPath = outputPathEdit->text();
    maker->createMixtape(outPath);
}

void MainWindow::handleProgress(const QString &msg) {
    statusBar()->showMessage(msg);
}

void MainWindow::handleError(const QString &msg) {
    QMessageBox::critical(this, "Error", msg);
}

void MainWindow::handleFinished(const QString &finalPath) {
    QMessageBox::information(this, "Done", "Mixtape created at:\n" + finalPath);
}
