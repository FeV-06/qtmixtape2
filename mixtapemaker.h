#ifndef MIXTAPEMAKER_H
#define MIXTAPEMAKER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QProcess>
#include <QVector>
#include <QPair>

struct SongSegment {
    QString url;       
    QString start;     
    QString end;       
};

class MixtapeMaker : public QObject {
    Q_OBJECT

public:
    explicit MixtapeMaker(QObject *parent = nullptr);

    
    void addSegment(const QString &url, const QString &start, const QString &end);

    
    void clearSegments();

    
    void createMixtape(const QString &outputPath);

signals:
    void progressMessage(const QString &msg);
    void errorMessage(const QString &msg);
    void finished(const QString &finalPath);

private:
    QVector<SongSegment> segments;

    QString downloadAudio(const QString &url);
    QString cutSegment(const QString &filePath, const QString &start, const QString &end);
    QString applyFade(const QString &filePath);
    QString mergeSegments(const QStringList &files, const QString &outputPath);
};

#endif
