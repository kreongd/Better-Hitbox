#include <Geode/Geode.hpp>
#include <eclipse.eclipse-menu/config.hpp>
#include "Eclipse.hpp"

#include <string_view>
#include <string>

using namespace geode::prelude;

static bool flag(std::string_view key) {
    return eclipse::config::getInternal<bool>(key, false);
}

bool eclipsemod::shouldShow(bool dead, bool dying) {
    //Keybinds Flip These Same Values
    return flag("level.showhitboxes")
        || (dead && flag("level.showhitboxes.ondeath"))
        || (dying && flag("player.noclip"));
}

void eclipsemod::disableTrail() {
    auto key = Mod::get()->getSettingValue<std::string>("eclipse-trail-key");
    if (!key.empty() && flag(key)) {
        eclipse::config::setInternal<bool>(key, false);
    }
}