#include "logstorage.hh"

#include <QDir>
#include <QFile>
#include <QTextStream>
#include <iostream>

LogStorage::LogStorage() {
  _path = std::getenv("WREYE_LOGS_DIRPATH");
  if (_path == nullptr) {
    _path = WREYE_LOGS_DIRPATH;
  }
}

void LogStorage::write(std::string fileName, std::string labels, double *values,
                       int size, std::string dirName) {
  _dirPath = QString(_path) + QString(dirName.data());
  QDir directory = QDir(_dirPath);

  if (!directory.exists(_dirPath))
    directory.mkpath(_dirPath);

  QString filePath =
      _dirPath + QString::fromStdString(fileName) + QString(".csv");
  QFile file(filePath);
  QTextStream stream(&file);

  if (!file.exists()) {
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
      return;

    stream << QString::fromStdString(labels + "\n");
  }

  if (!file.isOpen()) {
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Append))
      return;
  }

  stream << values[0];
  for (int i = 1; i < size; ++i) {
    stream << "," << values[i];
  }
  stream << "\n";
  file.close();
}
