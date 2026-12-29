#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "Trail.hpp"
#include "Settings.hpp"
#include "State.hpp"

using namespace geode::prelude;

class $modify(BHPlayLayer, PlayLayer) {
    static void onModify(auto& self) {
        //Run Before Eclipse So We Can See Hits Before Noclip
        (void)self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::VeryEarlyPre);
    }

    struct Fields {
        ~Fields() {trail::detach();}
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        trail::detach();
        trail::clear();

        state::ticked = state::tickEnding = state::hit = state::dying = false;
        Settings::get().load();

        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        (void)m_fields.self();
        return true;
    }

    void createObjectsFromSetupFinished() {
        PlayLayer::createObjectsFromSetupFinished();
        trail::attach(this);
    }

    void updateVisibility(float dt) override {
        PlayLayer::updateVisibility(dt);

        state::dying = state::hit;
        state::hit = false;
        trail::redraw(this);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        state::ticked = state::tickEnding = state::hit = state::dying = false;
        if (Settings::get().reset) trail::clear();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (object != m_anticheatSpike) state::hit = true;
        PlayLayer::destroyPlayer(player, object); //Noclip Is Left Alone
    }
};