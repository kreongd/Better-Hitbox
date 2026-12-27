#include "Settings.hpp"

using namespace geode::prelude;

Settings& Settings::get() {
    static Settings instance{};
    return instance;
}

void Settings::load() {
    auto mod = Mod::get();
    auto flag = [mod](char const* key) {
        return mod->getSettingValue<bool>(key);
    };
    auto num = [mod](char const* key) {
        return static_cast<float>(mod->getSettingValue<double>(key));
    };
    auto color = [mod](char const* key) {
        return ccc4FFromccc3B(mod->getSettingValue<ccColor3B>(key));
    };

    positions = static_cast<int>(mod->getSettingValue<int64_t>("positions"));
    noLimit = flag("no-limit");
    reset = flag("reset");
    darken = flag("darken");
    clickColors = flag("click-colors");
    holdColors = flag("hold-colors");
    opacity = num("opacity");
    fill = flag("fill") ? num("fill-opacity") * opacity : 0.f;
    thickness = flag("thick") ? 0.7f : 0.35f;
    press = color("press-color");
    release = color("release-color");
    hold = color("hold-color");
}