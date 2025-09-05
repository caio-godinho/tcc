#include "src/entity/eyeclient/ssleyeclient.h"
#include <src/entity/eyeupdater/eyeupdater.h>

EyeUpdater::EyeUpdater() {}

void EyeUpdater::updateRawWorld(SSLEyeClient &visionClient) {
  // If vision has updates, update the raw data of world objects
  if (visionClient.hasDetectionUpdate()) {
  }
}

void EyeUpdater::loop() {}

void EyeUpdater::initialization() {}
void EyeUpdater::finalization() {}
EyeUpdater::~EyeUpdater() {}
