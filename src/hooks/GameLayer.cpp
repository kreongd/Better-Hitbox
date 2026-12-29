#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "Trail.hpp"
#include "State.hpp"

using namespace geode::prelude;

class $modify(BHGameLayer, GJBaseGameLayer) {
#ifndef GEODE_IS_MACOS
    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);

        auto pl = PlayLayer::get();
        if (!pl || static_cast<GJBaseGameLayer*>(pl) != this || pl->m_isPaused || m_levelEndAnimationStarted) return;
        if (m_player1) trail::store(m_player1, 0);
        if (m_gameState.m_isDualMode && m_player2) trail::store(m_player2, 1);
    }
#else
    void processQueuedButtons(float dt, bool clearInputQueue) {
        GJBaseGameLayer::processQueuedButtons(dt, clearInputQueue);

        auto pl = PlayLayer::get();
        if (!pl || static_cast<GJBaseGameLayer*>(pl) != this || pl->m_isPaused || m_levelEndAnimationStarted) return;
        if (m_player1) trail::store(m_player1, 0);
        if (m_gameState.m_isDualMode && m_player2) trail::store(m_player2, 1);
    }
#endif
};