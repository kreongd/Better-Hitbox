#include "Trail.hpp"
#include "Settings.hpp"
#include "Eclipse.hpp"
#include "State.hpp"

#include <algorithm>
#include <deque>
#include <array>

using namespace geode::prelude;

namespace {
    struct Point {
        CCRect outer;
        CCRect inner;
        char click; // 0 None, 1 Press, 2 Release, 3 Hold
    };

    std::array<std::deque<Point>, 2> points;
    bool wasHolding[2] = {false, false};
    CCDrawNode* node = nullptr;

    CCRect visibleArea() {
        auto win = CCDirector::get()->getWinSize();
        CCPoint corners[] = {
            node->convertToNodeSpace(ccp(0, 0)),
            node->convertToNodeSpace(ccp(win.width, 0)),
            node->convertToNodeSpace(ccp(0, win.height)),
            node->convertToNodeSpace(ccp(win.width, win.height))
        };
        float minX = corners[0].x, maxX = minX;
        float minY = corners[0].y, maxY = minY;

        for (auto const& c : corners) {
            minX = std::min(minX, c.x);
            maxX = std::max(maxX, c.x);
            minY = std::min(minY, c.y);
            maxY = std::max(maxY, c.y);
        }
        return CCRect(minX, minY, maxX - minX, maxY - minY);
    }

    void box(CCRect const& r, ccColor4F col, float age) {
        auto const& sett = Settings::get();

        col.r = std::clamp(col.r - age, 0.0f, 1.0f);
        col.g = std::clamp(col.g - age, 0.0f, 1.0f);
        col.b = std::clamp(col.b - age, 0.0f, 1.0f);
        col.a = sett.opacity;

        CCPoint verts[] = {
            ccp(r.getMinX(), r.getMinY()),
            ccp(r.getMaxX(), r.getMinY()),
            ccp(r.getMaxX(), r.getMaxY()),
            ccp(r.getMinX(), r.getMaxY())
        };

        node->drawPolygon(
            verts, 4, ccc4f(col.r, col.g, col.b, sett.fill),
            sett.thickness, col, BorderAlignment::Inside
        );
    }
}

void trail::attach(PlayLayer* layer) {
    if (!layer || !layer->m_debugDrawNode || !layer->m_debugDrawNode->getParent()) {
        log::warn("[Better Hitbox]: Could Not Attach Trail Draw Node (Debug Draw Node Unavailable)");
        node = nullptr;
        return;
    }

    node = CCDrawNode::create();
    if (!node) {
        log::error("[Better Hitbox]: CCDrawNode::create() Failed");
        return;
    }

    node->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
    layer->m_debugDrawNode->getParent()->addChild(
        node, layer->m_debugDrawNode->getZOrder() + 1
    );
}

void trail::detach() {
    node = nullptr;

    for (auto& playerPoints : points) playerPoints.clear();
    wasHolding[0] = wasHolding[1] = false;
}

void trail::clear() {
    for (auto& playerPoints : points) playerPoints.clear();
    wasHolding[0] = wasHolding[1] = false;
    if (node) node->clear();
}

void trail::store(PlayerObject* player, int index) {
    if (!player || index < 0 || index > 1 || player->m_isDead) return;

    bool held = player->m_holdingButtons[static_cast<int>(PlayerButton::Jump)];
    char click = held ? 3 : 0;

    if (wasHolding[index] != held) click = held ? 1 : 2;
    wasHolding[index] = held;

    auto& playerPoints = points[index];
    playerPoints.push_back({
        player->getObjectRect(player->m_vehicleSize, player->m_vehicleSize),
        player->getObjectRect(0.3f, 0.3f),
        click
    });

    auto const& sett = Settings::get();
    if (!sett.noLimit) {
        auto maximum = static_cast<size_t>(std::max(sett.positions, 1));
        while (playerPoints.size() > maximum) playerPoints.pop_front();
    }
}

void trail::redraw(PlayLayer* layer) {
    if (!node || !layer || !layer->m_player1) return;

    node->clear();
    eclipsemod::disableTrail();

    bool dead = layer->m_player1->m_isDead || (layer->m_player2 && layer->m_player2->m_isDead);
    if (!eclipsemod::shouldShow(dead, state::dying)) return;

    auto const& sett = Settings::get();
    auto view = visibleArea();

    //Pass 0 = Outer Boxes, Pass 1 = Small Inner Boxes
    for (int pass = 0; pass < 2; pass++) {
        if ((pass == 0 && !sett.showOuter) || (pass == 1 && !sett.showInner)) continue;

        for (int playerIndex = 0; playerIndex < 2; playerIndex++) {
            auto const& playerPoints = points[playerIndex];
            auto count = playerPoints.size();
            size_t index = 0;

            for (auto const& point : playerPoints) {
                float age = 0.0f;

                if (sett.darken && count > 1) {
                    auto ageIndex = count - 1 - index;
                    age = 0.75f * static_cast<float>(ageIndex) / static_cast<float>(count - 1);
                }
                index++;

                auto const& r = pass == 0 ? point.outer : point.inner;
                if (!view.intersectsRect(r)) continue;

                ccColor4F col = pass == 0 ? ccc4f(1.0f, 0.0f, 0.0f, 1.0f) : ccc4f(0.0f, 0.0f, 1.0f, 1.0f);
                if (pass == 0 && sett.clickColors) {
                    if (point.click == 1) col = sett.press;
                    else if (point.click == 2) col = sett.release;
                    else if (point.click == 3 && sett.holdColors) col = sett.hold;
                }
                box(r, col, age);
            }
        }
    }
}
