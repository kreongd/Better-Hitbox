#pragma once
#include <Geode/Geode.hpp>

struct Settings {
    int positions = 480;

    bool noLimit = false;
    bool reset = true;
    bool darken = true;
    bool showOuter = true;
    bool showInner = true;
    bool clickColors = true;
    bool holdColors = false;

    float opacity = 1.0f;
    float fill = 0.0f;
    float thickness = 0.35f;

    cocos2d::ccColor4F press{};
    cocos2d::ccColor4F release{};
    cocos2d::ccColor4F hold{};

    static Settings& get();
    void load();
};
