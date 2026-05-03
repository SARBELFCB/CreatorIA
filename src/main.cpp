#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include "Menu.hpp"

using namespace geode::prelude;

class $modify(MyEditorLayer, LevelEditorLayer) {

    bool init(GJGameLevel* level, bool p1) {
        if (!LevelEditorLayer::init(level, p1)) return false;
        this->createIAGeneratorButton();
        return true;
    }

    void createIAGeneratorButton() {
        auto menu = this->getChildByID("right-side-menu");

        if (!menu) {
            menu = CCMenu::create();
            menu->setPosition({40, 280});
            this->addChild(menu, 100);
        }

        auto spr = ButtonSprite::create("IA", "goldFont.fnt", "GJ_button_01.png", .8f);
        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyEditorLayer::onOpenIAMenu)
        );
        btn->setID("ia-generator-button");
        menu->addChild(btn);
        menu->updateLayout();
    }

    void onOpenIAMenu(CCObject* sender) {
        IAMenu::create(this)->show();
    }
};
