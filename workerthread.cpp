#include "workerthread.h"

QMutex WorkerThread::mutex;

WorkerThread::WorkerThread(const QString& inputDirectory,
                           const QString& maskInputFiles,
                           const bool deleteInputFiles,
                           const QString& outputDirectory,
                           const QString& action,
                           const bool timer,
                           const QString& period,
                           const QString& xorValue,
                           QObject* parent)
    : QThread(parent),
    inputDirectory(inputDirectory),
    maskInputFiles(maskInputFiles),
    deleteInputFiles(deleteInputFiles),
    outputDirectory(outputDirectory),
    action(action),
    timer(timer),
    period(period),
    xorValue(xorValue)
{}

void WorkerThread::run() {
    if (!inputDirectory.isEmpty()) {
        if (timer) {
            bool ok = false;
            quint64 interval = period.toLongLong(&ok);
            if (ok) {
                QTimer *timer = new QTimer(this);
                connect(timer, &QTimer::timeout, this, processDirectory);
                timer->start(interval * 1000);
            }
        }
        else {
            qDebug() << "worker run";
            processDirectory();
        }
    }
}

bool WorkerThread::processFileWithXOR(const QString& inputFilePath,
                                    const QString& outputFilePath,
                                    const QByteArray& xorKey,
                                    const bool deleteInputFiles,
                                    const QString& action) {
    qDebug() << "process file " << inputFilePath << " " << outputFilePath;
    QFile inputFile(inputFilePath);
    QFile outputFile(outputFilePath);

    // Открываем входной файл для чтения в бинарном режиме
    if (!inputFile.open(QIODevice::ReadOnly)) {
        return false;
    }

    // Открываем выходной файл для записи в бинарном режиме
    if (!outputFile.open(QIODevice::WriteOnly)) {
        inputFile.close();
        return false;
    }

    if (outputFile.exists() && action == "Modification") {
        QFileInfo fi(outputFilePath);
        QString filename = fi.absolutePath() + fi.baseName() + "1" + "." + fi.completeSuffix();
        outputFile.rename(filename);
    }

    const int bufferSize = 8; // Размер буфера — 8 байт
    char buffer[bufferSize];
    qint64 bytesRead;

    // Читаем файл блоками по 8 байт, пока не достигнем конца файла
    while ((bytesRead = inputFile.read(buffer, bufferSize)) > 0) {
        QByteArray processedData;

        // Выполняем XOR для каждого байта в блоке
        for (int i = 0; i < bytesRead; ++i) {
            processedData.append(buffer[i] ^ xorKey[i]);
        }

        // Записываем результат в выходной файл
        if (outputFile.write(processedData) != processedData.size()) {
            inputFile.close();
            outputFile.close();
            return false;
        }
    }

    if (deleteInputFiles) {
        inputFile.remove();
    }

    // Закрываем файлы
    inputFile.close();
    outputFile.close();

    return true;
}

QByteArray WorkerThread::stringToByteArray8(const QString& str) {
    QByteArray byteArray = str.toUtf8(); // кодируем в UTF‑8

    if (byteArray.size() < 8) {
        // дополняем нулями до 8 байт
        byteArray.resize(8, '\0');
    } else {
        // усекаем до 8 байт
        byteArray = byteArray.left(8);
    }

    return byteArray;
}

void WorkerThread::processDirectory()
{
    QMutexLocker locker(&mutex);
    QDir input(inputDirectory);
    QStringList nameFilters = maskInputFiles.split(" ");
    QStringList inputFiles = input.entryList(nameFilters, QDir::Files);
    if (outputDirectory.isEmpty()) {
        outputDirectory = inputDirectory;
    }
    QByteArray xorKey = stringToByteArray8(xorValue);
    for (QString file : inputFiles) {
        QFileInfo fi(file);
        processFileWithXOR(inputDirectory + "/" + file, outputDirectory + "/" + fi.fileName(), xorKey, deleteInputFiles, action);
    }
}
