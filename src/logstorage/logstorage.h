#ifndef LOGSTORAGE_H
#define LOGSTORAGE_H

#include <QMap> // <-- Include QMap
#include <QString>
#include <string>

// Forward-declare Qt classes to keep header clean
class QFile;
class QTextStream;

class LogStorage {
public:
  LogStorage();
  ~LogStorage(); // <-- Add a destructor

  void write(std::string fileName, std::string labels, double *values, int size,
             std::string dirName);

private:
  const char *_path;
  // QString _dirPath; // This is no longer needed as a member

  // --- New Members ---
  // Maps to store open files and streams, keyed by the full file path
  QMap<QString, QFile *> _openFiles;
  QMap<QString, QTextStream *> _openStreams;

  // --- Helper Function (optional, but clean) ---
  QTextStream *getStream(const QString &filePath, const QString &labels);
};

#endif // LOGSTORAGE_H
