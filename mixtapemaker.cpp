#include "mixtapemaker.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QDir>

MixtapeMaker::MixtapeMaker(QObject *parent) : QObject(parent) {}

void MixtapeMaker::addSegment(const QString &url, const QString &start, const QString &end) {
    SongSegment seg{url, start, end};
    segments.append(seg);
}

void MixtapeMaker::clearSegments() {
    segments.clear();
}

void MixtapeMaker::createMixtape(const QString &outputFile) {
    QStringList args;
    args << "-y";  
    args << "-i" << "input.mp3";   
    args << outputFile;

    QProcess *process = new QProcess(this);

    connect(process, &QProcess::readyReadStandardOutput, this, [process]() {
        qDebug() << process->readAllStandardOutput();
    });

    connect(process, &QProcess::readyReadStandardError, this, [process]() {
        qDebug() << process->readAllStandardError();
    });

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int exitCode, QProcess::ExitStatus status) {
        if (status == QProcess::NormalExit && exitCode == 0) {
            emit finished("Mixtape created successfully!");
        } else {
            emit errorMessage("ffmpeg failed!");
        }
    });

    process->start("ffmpeg", args);
}




QString MixtapeMaker::downloadAudio(const QString &url) {
    QString outFile = QDir::tempPath() + "/yt_audio.%(ext)s";
    QStringList args = {"-x", "--audio-format", "mp3", "-o", outFile, url};

    QProcess proc;
    proc.start("yt-dlp", args);
    proc.waitForFinished(-1);

    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        return QString();
    }

    
    return QDir::tempPath() + "/yt_audio.mp3";
}

QString MixtapeMaker::cutSegment(const QString &filePath, const QString &start, const QString &end) {
    QString outFile = QDir::tempPath() + "/cut_" + QFileInfo(filePath).baseName() + ".mp3";
    QStringList args = {"-i", filePath, "-ss", start, "-to", end, "-c", "copy", outFile};

    QProcess proc;
    proc.start("ffmpeg", args);
    proc.waitForFinished(-1);

    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        return QString();
    }
    return outFile;
}

QString MixtapeMaker::applyFade(const QString &filePath) {
    QString outFile = QDir::tempPath() + "/fade_" + QFileInfo(filePath).baseName() + ".mp3";
    QStringList args = {"-i", filePath, "-af", "afade=t=in:ss=0:d=3,afade=t=out:st=-3:d=3", outFile};

    QProcess proc;
    proc.start("ffmpeg", args);
    proc.waitForFinished(-1);

    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        return QString();
    }
    return outFile;
}

QString MixtapeMaker::mergeSegments(const QStringList &files, const QString &outputPath) {
    QString listFile = QDir::tempPath() + "/file_list.txt";
    QFile f(listFile);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
        return QString();

    QTextStream out(&f);
    for (const QString &file : files) {
        out << "file '" << file << "'\n";
    }
    f.close();

    QStringList args = {"-f", "concat", "-safe", "0", "-i", listFile, "-c", "copy", outputPath};

    QProcess proc;
    proc.start("ffmpeg", args);
    proc.waitForFinished(-1);

    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        return QString();
    }
    return outputPath;
}
