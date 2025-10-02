#include "include/entity/eyeclient/ssleyeclient.h"
#include "include/entity/eyeupdater/eyeupdater.h"
#include <QCoreApplication>
#include <QDebug>
#include <QLoggingCategory>

// Define a logging category for the main application entry point.
Q_LOGGING_CATEGORY(MAIN_TEST_EYEUPDATER, "main_test_eyeupdater")

int main(int argc, char *argv[]) {
  QCoreApplication a(argc, argv);

  qCInfo(MAIN_TEST_EYEUPDATER) << "Starting EyeClient and EyeUpdater...";

  // Use the real SSL Eye Client to connect to the vision system
  SSLEyeClient client = SSLEyeClient(10020);

  // The updater processes data received by the client
  EyeUpdater updater = EyeUpdater(&client);

  // Set the frequency of the updater's loop (e.g., 60 times per second)
  updater.setLoopFrequency(60);

  // Start the client and updater threads. Their internal loops will now run.
  client.start();
  updater.start();

  qCInfo(MAIN_TEST_EYEUPDATER)
      << "Client and Updater are running. Press Ctrl+C to exit.";

  // a.exec() starts the Qt event loop, which is necessary for threads and other
  // Qt functionalities to work correctly. It keeps the application alive.
  return a.exec();
}
