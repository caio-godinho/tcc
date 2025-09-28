#include "src/entity/eyeclient/ssleyeclient.h"
#include "src/entity/eyeupdater/eyeupdater.h"
#include "src/gui/maingui.h"
#include "src/utils/fieldtype.h"
#include <QCoreApplication>
#include <QDebug>
#include <QLoggingCategory>
#include <qloggingcategory.h>

Q_LOGGING_CATEGORY(MAIN_TEST_GUI, "MAIN_TEST_GUI")

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  // Use the real SSL Eye Client to connect to the vision system
  SSLEyeClient client = SSLEyeClient(10020);

  // The updater processes data received by the client
  EyeUpdater updater = EyeUpdater(&client);

  // Set the frequency of the updater's loop (e.g., 60 times per second)
  updater.setLoopFrequency(60);
  client.setLoopFrequency(60);

  qCDebug(MAIN_TEST_GUI) << "Starting Client and Updater";
  client.start();
  updater.start();

  // Create GUI
  EyeGUI::MainGUI mainGUI =
      EyeGUI::MainGUI(FieldTypes::FieldType::VISION, &client, &updater);

  qCInfo(MAIN_TEST_GUI) << "GUI is running. Press Ctrl+C to exit.";

  // Start GUI
  mainGUI.show();

  // Run app
  // a.exec() starts the Qt event loop, which is necessary for threads and other
  // Qt functionalities to work correctly. It keeps the application alive.
  a.exec();

  // Close GUI
  mainGUI.close();
  return 0;
}
