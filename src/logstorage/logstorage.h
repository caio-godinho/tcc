#ifndef LOGSTORAGE_H
#define LOGSTORAGE_H

#include "src/utils/wrtimer.h"
#include <QString>

class LogStorage {
public:
  LogStorage();
  void write(std::string fileName, std::string labels, double *values, int size,
             std::string dirName);
  QString _dirPath;
  QString _path;
};

#endif // LOGSTORAGE_H
