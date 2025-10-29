#include "logstorage.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>        // Required for directory clearing
#include <QLoggingCategory> // Required for Qt logging
#include <QTextStream>

// 1. Define the logging category at the top of the .cpp file
Q_LOGGING_CATEGORY(LOGSTORAGE, "[LOGSTORAGE]");

LogStorage::LogStorage() {
  // Get path from environment or macro
  _path = std::getenv("WREYE_LOGS_DIRPATH");
  if (_path == nullptr) {
    _path = WREYE_LOGS_DIRPATH;
  }

  // --- Clear the directory on startup ---
  QDir dir(_path);

  if (!dir.exists()) {
    // Use qCInfo for informational messages
    qCInfo(LOGSTORAGE) << "Log directory doesn't exist, nothing to clear:"
                       << _path;
    return;
  }

  dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot);
  QFileInfoList entries = dir.entryInfoList();

  for (const QFileInfo &entry : entries) {
    if (entry.isDir()) {
      QDir subDir(entry.filePath());
      if (!subDir.removeRecursively()) {
        // Use qCWarning for warnings/errors
        qCWarning(LOGSTORAGE)
            << "Could not remove directory:" << entry.filePath();
      }
    } else {
      if (!QFile::remove(entry.filePath())) {
        qCWarning(LOGSTORAGE) << "Could not remove file:" << entry.filePath();
      }
    }
  }
}

// 2. Destructor is now part of the file
// This cleans up all files/streams when LogStorage is destroyed
LogStorage::~LogStorage() {
  // qDeleteAll handles deleting all pointers in the maps
  qDeleteAll(_openStreams);
  qDeleteAll(_openFiles);
}

void LogStorage::write(std::string fileName, std::string labels, double *values,
                       int size, std::string dirName) {

  QString dirPath = QString(_path) + QString(dirName.data());
  QString filePath =
      dirPath + QString::fromStdString(fileName) + QString(".csv");

  QTextStream *stream = getStream(filePath, QString::fromStdString(labels));

  if (!stream) {
    // 3. Replaced std::cerr with qCWarning
    qCWarning(LOGSTORAGE) << "Error: Could not get or open stream for"
                          << filePath;
    return;
  }

  *stream << values[0];
  for (int i = 1; i < size; ++i) {
    *stream << "," << values[i];
  }
  *stream << "\n";

  // Flush to ensure data is written to disk immediately
  stream->flush();

  // No file.close() here; destructor handles it
}

QTextStream *LogStorage::getStream(const QString &filePath,
                                   const QString &labels) {

  // Return existing stream if file is already open
  if (_openStreams.contains(filePath)) {
    return _openStreams.value(filePath);
  }

  // --- File is not open, create and store it ---
  QDir directory;
  QString dirPath = QFileInfo(filePath).path();
  if (!directory.exists(dirPath))
    directory.mkpath(dirPath);

  QFile *file = new QFile(filePath);
  bool isNewFile = !file->exists();

  if (!file->open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append)) {
    // 4. Added logging for this failure case
    qCWarning(LOGSTORAGE) << "Failed to open file:" << filePath;
    delete file;
    return nullptr;
  }

  QTextStream *stream = new QTextStream(file);

  if (isNewFile) {
    *stream << labels << "\n";
  }

  // Store the new objects
  _openFiles.insert(filePath, file);
  _openStreams.insert(filePath, stream);

  return stream;
}
