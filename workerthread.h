#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include <QThread>
#include <QMutex>
#include <QTimer>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QMessageBox>

class WorkerThread : public QThread
{
    Q_OBJECT
public:
    WorkerThread(const QString& inputDirectory,
                 const QString& maskInputFiles,
                 const bool deleteInputFiles,
                 const QString& outputDirectory,
                 const QString& action,
                 const bool timer,
                 const QString& period,
                 const QString& xorValue,
                 QObject* parent = nullptr);
protected:
    void run() override;
private:
    QString inputDirectory;
    QString maskInputFiles;
    bool deleteInputFiles;
    QString outputDirectory;
    QString action;
    bool timer;
    QString period;
    QString xorValue;

    static QMutex mutex;

    void processDirectory();
    QByteArray stringToByteArray8(const QString &str);
    bool processFileWithXOR(const QString& inputFilePath,
                            const QString& outputFilePath,
                            const QByteArray& xorKey,
                            const bool deleteInputFiles, const QString &action);
};

#endif // WORKERTHREAD_H
