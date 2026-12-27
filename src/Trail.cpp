#include "Trail.hpp"
#include "Settings.hpp"
#include "Eclipse.hpp"
#include "State.hpp"

#include <algorithm>
#include <deque>

using namespace geode::prelude;

namespace {
    struct Point {
        CCRect outer;
        CCRect inner;
        char click; // 0 None, 1 Press, 2 Release, 3 Hold
    };

    std::deque<Point> points;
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
        auto const& s = Settings::get();
        col.r = std::clamp(col.r - age, 0.f, 1.f);
        col.g = std::clamp(col.g - age, 0.f, 1.f);
        col.b = std::clamp(col.b - age, 0.f, 1.f);
        col.a = s.opacity;

        CCPoint verts[] = {
            ccp(r.getMinX(), r.getMinY()),
            ccp(r.getMaxX(), r.getMinY()),
            ccp(r.getMaxX(), r.getMaxY()),
            ccp(r.getMinX(), r.getMaxY())
        };
        node->drawPolygon(
            verts, 4, ccc4f(col.r, col.g, col.b, s.fill),
            s.thickness, col, BorderAlignment::Inside
        );
    }
}

void trail::attach(PlayLayer* layer) {
    node = CCDrawNode::create();
    node->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
    layer->m_debugDrawNode->getParent()->addChild(
        node, layer->m_debugDrawNode->getZOrder() + 1
    );
}

void trail::detach() {
    node = nullptr;
    points.clear();
}

void trail::clear() {
    points.clear();
    wasHolding[0] = wasHolding[1] = false;
    if (node) node->clear();
}

void trail::store(PlayerObject* player, int index) {
    if (player->m_isDead) return;

    bool held = player->m_holdingButtons[static_cast<int>(PlayerButton::Jump)];
    char click = held ? 3 : 0;
    if (wasHolding[index] != held) click = held ? 1 : 2;
    wasHolding[index] = held;

    points.push_back({
        player->getObjectRect(player->m_vehicleSize, player->m_vehicleSize),
        player->getObjectRect(0.3f, 0.3f),
        click
    });

    auto const& s = Settings::get();
    if (!s.noLimit) {
        while (points.size() > static_cast<size_t>(s.positions)) points.pop_front();
    }
}

void trail::redraw(PlayLayer* layer) {
    if (!node) return;
    node->clear();
    eclipsemod::disableTrail();

    bool dead = layer->m_player1->m_isDead || (layer->m_player2 && layer->m_player2->m_isDead);
    if (!eclipsemod::shouldShow(dead, state::dying)) return;

    auto const& s = Settings::get();
    int max = s.noLimit ? std::max(s.positions, 480) : s.positions;
    float decrement = 0.75f / static_cast<float>(max);
    auto view = visibleArea();

    //Pass 0 = Outer Boxes, Pass 1 = Small Inner Boxes
    for (int pass = 0; pass < 2; pass++) {
        size_t i = 0;
        for (auto const& p : points) {
            float age = s.darken ? (points.size() - i) * decrement : 0.f;
            i++;

            auto const& r = pass == 0 ? p.outer : p.inner;
            if (!view.intersectsRect(r)) continue;

            ccColor4F col = pass == 0 ? ccc4f(1, 0, 0, 1) : ccc4f(0, 0, 1, 1);
            if (pass == 0 && s.clickColors) {
                if (p.click == 1) col = s.press;
                else if (p.click == 2) col = s.release;
                else if (p.click == 3 && s.holdColors) col = s.hold;
            }
            box(r, col, age);
        }
    }
}