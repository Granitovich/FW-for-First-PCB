#include "StorageManager.hpp"
#include "DisplayDriver/Constants/Version.h"
#include "eeprom_emul.h"
#include "eeprom_emul_types.h"
#include "main.h"

bool Application::StorageManager::restoreDefaultSettings() {
  settingsData.animationTime = AnimationTimeModes::AnimationTime_1s;
  settingsData.brightLevel = BrightnessModes::Brightness_MAX;
  settingsData.sensorTime = SensorTimeModes::SensorTime_1s;
  settingsData.currentMode = CurrentModes::AnimationMode;

  settingsData.versionMajor = version.MAJOR;
  settingsData.versionMinor = version.MINOR;
  settingsData.versionPatch = version.PATCH;

  if (!writeSettings(settingsData)) {
    return false;
  }
  return true;
}

bool Application::StorageManager::restoreSettings() {
  HAL_FLASH_Unlock();
  EE_Init(EE_FORCED_ERASE);

  if (EE_OK != EE_ReadVariable16bits(VirtualAddress::BrightnessAddress,
                                     &settingsData.brightLevel) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::AnimationTimeAddress,
                                     &settingsData.animationTime) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::SensorTimeAddress,
                                     &settingsData.sensorTime) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::CurrentModeAddreess,
                                     &settingsData.currentMode) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::CurrentVersionMajor,
                                     &settingsData.versionMajor) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::CurrentVersionMinor,
                                     &settingsData.versionMinor) ||
      EE_OK != EE_ReadVariable16bits(VirtualAddress::CurrentVersionParch,
                                     &settingsData.versionPatch) ||
      !verifyData(settingsData)) 
      {
    EE_Format(EE_FORCED_ERASE);
    EE_Init(EE_FORCED_ERASE);

    restoreDefaultSettings();
  }

  return true;
}

bool Application::StorageManager::writeSettings(SettingsData &data) {
  if (data.brightLevel != 0) {
    settingsData.brightLevel = data.brightLevel;

    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::BrightnessAddress,
                                        settingsData.brightLevel)) {
      return false;
    }
  }

  if (data.animationTime != 0) {
    settingsData.animationTime = data.animationTime;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::AnimationTimeAddress,
                                        settingsData.animationTime)) {
      return false;
    }
  }

  if (data.sensorTime != 0) {
    settingsData.sensorTime = data.sensorTime;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::SensorTimeAddress,
                                        settingsData.sensorTime)) {
      return false;
    }
  }

  if (data.currentMode != 0) {
    settingsData.currentMode = data.currentMode;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::CurrentModeAddreess,
                                        settingsData.currentMode)) {
      return false;
    }
  }
  if (data.versionMajor != 0) {
    settingsData.versionMajor = data.versionMajor;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::CurrentVersionMajor,
                                        settingsData.versionMajor)) {
      return false;
    }
  }
  if (data.versionMinor != 0) {
    settingsData.versionMinor = data.versionMinor;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::CurrentVersionMinor,
                                        settingsData.versionMinor)) {
      return false;
    }
  }
  if (data.versionPatch != 0) {
    settingsData.versionPatch = data.versionPatch;
    if (EE_OK != EE_WriteVariable16bits(VirtualAddress::CurrentVersionParch,
                                        settingsData.versionPatch)) {
      return false;
    }
  }

  return true;
}

bool Application::StorageManager::verifyData(SettingsData &data) {

  if ((data.brightLevel != BrightnessModes::Brightness_5)  &&
      (data.brightLevel != BrightnessModes::Brightness_10) &&
      (data.brightLevel != BrightnessModes::Brightness_30) &&
      (data.brightLevel != BrightnessModes::Brightness_40) &&
      (data.brightLevel != BrightnessModes::Brightness_MAX)) {
    return false;
  }

  if ((data.animationTime != AnimationTimeModes::AnimationTime_1s)  &&
      (data.animationTime != AnimationTimeModes::AnimationTime_3s)  &&
      (data.animationTime != AnimationTimeModes::AnimationTime_5s)  &&
      (data.animationTime != AnimationTimeModes::AnimationTime_10s) &&
      (data.animationTime != AnimationTimeModes::AnimationTime_25s)) {
    return false;
  }

  if ((data.sensorTime != SensorTimeModes::SensorTime_1s)  &&
      (data.sensorTime != SensorTimeModes::SensorTime_3s)  &&
      (data.sensorTime != SensorTimeModes::SensorTime_5s)  &&
      (data.sensorTime != SensorTimeModes::SensorTime_10s) &&
      (data.sensorTime != SensorTimeModes::SensorTime_25s)) {
    return false;
  }

  if ((data.currentMode != CurrentModes::SettingsMode)  &&
      (data.currentMode != CurrentModes::AnimationMode) &&
      (data.currentMode != CurrentModes::SensorMode)) {
    return false;
  }

  if ((data.versionMajor != version.MAJOR) &&
      (data.versionMinor != version.MINOR) &&
      (data.versionPatch != version.PATCH)) {
    return false;
  }

  return true;
}

etl::string<Application::StorageManager::versionBufferSize>
Application::StorageManager::getVersion() const {
  etl::string<versionBufferSize> ver;

  char versionBuf[versionBufferSize];
  snprintf(versionBuf, sizeof(versionBuf), "%u.%u.%u",
           settingsData.versionMajor, settingsData.versionMinor,
           settingsData.versionPatch);
  ver.repair();

  ver = versionBuf;
  return ver;
}

etl::string<Application::StorageManager::versionBufferSize>
Application::StorageManager::getBrightness() const {
  etl::string<versionBufferSize> ver;

  char versionBuf[versionBufferSize];

  switch (settingsData.brightLevel) {
  case BrightnessModes::Brightness_5: {
    snprintf(versionBuf, sizeof(versionBuf), "5 %%");
    break;
  }
  case BrightnessModes::Brightness_10: {
    snprintf(versionBuf, sizeof(versionBuf), "10%%");
    break;
  }
  case BrightnessModes::Brightness_30: {
    snprintf(versionBuf, sizeof(versionBuf), "30%%");
    break;
  }
  case BrightnessModes::Brightness_40: {
    snprintf(versionBuf, sizeof(versionBuf), "40%%");
    break;
  }
  case BrightnessModes::Brightness_MAX: {
    snprintf(versionBuf, sizeof(versionBuf), "MAX");
  }
  }
  ver.repair();

  ver = versionBuf;
  return ver;
}

etl::string<Application::StorageManager::versionBufferSize>
Application::StorageManager::getAnimationTime() const {
  etl::string<versionBufferSize> ver;

  char versionBuf[versionBufferSize];

  switch (settingsData.animationTime) {
  case AnimationTimeModes::AnimationTime_1s: {
    snprintf(versionBuf, sizeof(versionBuf), " 1s");
    break;
  }
  case AnimationTimeModes::AnimationTime_3s: {
    snprintf(versionBuf, sizeof(versionBuf), " 3s");
    break;
  }
  case AnimationTimeModes::AnimationTime_5s: {
    snprintf(versionBuf, sizeof(versionBuf), " 5s");
    break;
  }
  case AnimationTimeModes::AnimationTime_10s: {
    snprintf(versionBuf, sizeof(versionBuf), "10s");
    break;
  }
  case AnimationTimeModes::AnimationTime_25s: {
    snprintf(versionBuf, sizeof(versionBuf), "25s");
    break;
  }
  }
  ver.repair();

  ver = versionBuf;
  return ver;
}

etl::string<Application::StorageManager::versionBufferSize>
Application::StorageManager::getSensorTime() const {
  etl::string<versionBufferSize> ver;

  char versionBuf[versionBufferSize];

  switch (settingsData.sensorTime) {
  case SensorTimeModes::SensorTime_1s: {
    snprintf(versionBuf, sizeof(versionBuf), " 1s");
    break;
  }
  case SensorTimeModes::SensorTime_3s: {
    snprintf(versionBuf, sizeof(versionBuf), " 3s");
    break;
  }
  case SensorTimeModes::SensorTime_5s: {
    snprintf(versionBuf, sizeof(versionBuf), " 5s");
    break;
  }
  case SensorTimeModes::SensorTime_10s: {
    snprintf(versionBuf, sizeof(versionBuf), "10s");
    break;
  }
  case SensorTimeModes::SensorTime_25s: {
    snprintf(versionBuf, sizeof(versionBuf), "25s");
    break;
  }
  }
  ver.repair();

  ver = versionBuf;
  return ver;
}

uint32_t Application::StorageManager::getSensorTimeDelay()
{
  uint32_t sensorTime =  0;
  
  switch (settingsData.sensorTime) 
  {
    case SensorTimeModes::SensorTime_1s: {
      sensorTime = 1;
      break;
    }
    case SensorTimeModes::SensorTime_3s: {
      sensorTime = 3;
      break;
    }
    case SensorTimeModes::SensorTime_5s: {
      sensorTime = 5;
      break;
    }
    case SensorTimeModes::SensorTime_10s: {
      sensorTime = 10;
      break;
    }
    case SensorTimeModes::SensorTime_25s: {
      sensorTime = 25;
      break;
    }
  }

  return sensorTime;
}

uint32_t Application::StorageManager::getAnimationTimeDelay()
{
  uint32_t animationTime =  0;
  
  switch (settingsData.animationTime) 
  {
    case AnimationTimeModes::AnimationTime_1s: {
      animationTime = 1;
      break;
    }
    case AnimationTimeModes::AnimationTime_3s: {
      animationTime = 3;
      break;
    }
    case AnimationTimeModes::AnimationTime_5s: {
      animationTime = 5;
      break;
    }
    case AnimationTimeModes::AnimationTime_10s: {
      animationTime = 10;
      break;
    }
    case AnimationTimeModes::AnimationTime_25s: {
      animationTime = 25;
      break;
    }
  }

  return animationTime;
}