#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QProcess>
#include "mixtapemaker.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addSongRow();
    void makeMixtape();
    void handleProgress(const QString &msg);
    void handleError(const QString &msg);
    void handleFinished(const QString &finalPath);

private:
    QTableWidget *tableSongs;
    QPushButton *btnAdd;
    QPushButton *btnMake;
    QLineEdit *outputPathEdit;

    MixtapeMaker *maker;
};

#endif
