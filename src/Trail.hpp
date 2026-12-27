#pragma once
#include <Geode/Geode.hpp>

namespace trail {
    void attach(PlayLayer* layer);
    void detach();
    void clear();
    void store(PlayerObject* player, int index);
    void redraw(PlayLayer* layer);
}