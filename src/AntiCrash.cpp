#include "AntiCrash.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
using namespace geode::prelude;

class $modify(SafeLevelEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool p1) {
        if (!level) return false;
        bool result = false;
        try {
            result = LevelEditorLayer::init(level, p1);
        } catch (...) {
            Notification::create("Editor failed to load safely", NotificationIcon::Error)->show();
            return false;
        }
        return result;
    }
};

void AntiCrash::init() {}
