#pragma once
#include <Geode/Geode.hpp>

struct Settings {
    int positions = 480;
    bool noLimit, reset, darken, clickColors, holdColors;
    float opacity, fill, thickness;
    cocos2d::ccColor4F press, release, hold;

    static Settings& get();
    void load();
};