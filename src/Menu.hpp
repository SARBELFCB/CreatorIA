#pragma once
#include <Geode/Geode.hpp>
using namespace geode::prelude;

class IAMenu : public geode::Popup {
protected:
    LevelEditorLayer* m_editor;
    geode::TextInput* m_input;
    CCLabelBMFont* m_statusLabel;
    CCMenuItemSpriteExtra* m_plusBtn;
    bool m_feedbackPlusVisible;

    bool init(LevelEditorLayer* editor);
    void onGenerate(CCObject* sender);
    void onFeedback(CCObject* sender);
    void onPlusButton(CCObject* sender);
    void onClose(CCObject* sender) override;

public:
    static IAMenu* create(LevelEditorLayer* editor);
};
