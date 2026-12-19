#include "SoundMgr.h"
#include "Config.h"

SoundMgr& SoundMgr::getInstance() {
    static SoundMgr instance;
    return instance;
}

bool SoundMgr::isSupported() const {
    return BOOK32_HAS_BUZZER != 0 || BOOK32_HAS_SPEAKER != 0;
}

void SoundMgr::init() {
    _enabled = false;
    _initialized = true;
}

void SoundMgr::beep() {
    // The TRMNL OG build has no buzzer or speaker.
}

void SoundMgr::tone(unsigned hz) {
    (void)hz;
}

void SoundMgr::setEnabled(bool enabled, bool persist) {
    (void)persist;
    _enabled = isSupported() && enabled;
}

void SoundMgr::save() {
    // No sound settings are used in this build.
}
