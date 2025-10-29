#include "config/constants.h"
#include "config/parser/parser.h"
#include "src/entity/eyeclient/ssleyeclient.h"
#include "src/entity/eyeupdater/eyeupdater.h"
#include "src/gui/maingui.h"
#include "src/utils/fieldtype.h"
#include <QCoreApplication>
#include <QDebug>
#include <QLoggingCategory>
#include <qloggingcategory.h>

Q_LOGGING_CATEGORY(MAIN_TEST_GUI, "[MAIN_TEST_GUI]")

int main(int argc, char *argv[]) {
  Config::initialize();
  Const::initialize();

  QApplication app(argc, argv);

  // std::cout << Const::KalmanFilter::TwoD::x_p;

  // Use the real SSL Eye Client to connect to the vision system
  // SSLEyeClient client = SSLEyeClient(Const::Simulator::port);
  SSLEyeClient client = SSLEyeClient(Const::Vision::port);

  // The updater processes data received by the client
  EyeUpdater updater = EyeUpdater(&client);

  // Set the frequency of the updater's loop (e.g., 60 times per second)
  // updater.setLoopFrequency(60);
  // client.setLoopFrequency(60);

  qCDebug(MAIN_TEST_GUI) << "Starting Client and Updater";
  client.start();
  updater.start();

  // Create GUI
  EyeGUI::MainGUI mainGUI =
      EyeGUI::MainGUI(FieldTypes::FieldType::VISION, &client, &updater);

  // Start GUI
  mainGUI.show();

  // Run app
  // a.exec() starts the Qt event loop, which is necessary for threads and other
  // Qt functionalities to work correctly. It keeps the application alive.
  app.exec();

  // Close GUI
  mainGUI.close();

  return 0;
}
