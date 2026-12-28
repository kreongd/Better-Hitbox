#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "Trail.hpp"
#include "State.hpp"

using namespace geode::prelude;

class $modify(BHGameLayer, GJBaseGameLayer) {
    void processQueuedButtons(float dt, bool clearInputQueue) {
        GJBaseGameLayer::processQueuedButtons(dt, clearInputQueue);

        auto pl = PlayLayer::get();
        if (pl && !pl->m_isPaused) state::ticked = true;
    }

    void checkRepellPlayer() {
        GJBaseGameLayer::checkRepellPlayer();
        state::tickEnding = true;
    }

    void updateCamera(float dt) {
        GJBaseGameLayer::updateCamera(dt);

        if (!state::tickEnding) return;
        state::tickEnding = false;

        auto pl = PlayLayer::get();
        if (!pl || static_cast<GJBaseGameLayer*>(pl) != this || pl->m_isPaused || m_levelEndAnimationStarted) return;

        if (m_player1) trail::store(m_player1, 0);
        if (m_player2 && m_player2->isRunning()) trail::store(m_player2, 1);
    }

    void update(float dt) {
        GJBaseGameLayer::update(dt);

        auto pl = PlayLayer::get();
        if (!pl || static_cast<GJBaseGameLayer*>(pl) != this) return;

        if (state::ticked || (pl->m_player1 && pl->m_player1->m_isDead)) {
            state::ticked = false;
            state::dying = state::hit;
            state::hit = false;
            trail::redraw(pl);
        }
    }
};
