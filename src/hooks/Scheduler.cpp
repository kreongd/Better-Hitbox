#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "Trail.hpp"
#include "Settings.hpp"
#include <algorithm>

using namespace geode::prelude;

//Keeps The Trail Up To Date While Paused
class $modify(BHScheduler, CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);

        Settings::get().load();

        auto pl = PlayLayer::get();
        if (pl && pl->m_isPaused) trail::redraw(pl);
    }
};
