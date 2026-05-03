#include "Menu.hpp"
#include "PromptAnalyzer.hpp"
#include "LevelCompleteAI.hpp"
#include "FeedbackMenu.hpp"
#include "DeleteTextLimit.hpp"
using namespace geode::prelude;

bool IAMenu::init(LevelEditorLayer* editor) {
    if (!geode::Popup::init(300, 260)) return false;
    m_editor = editor;
    m_feedbackPlusVisible = false;

    auto titleLabel = CCLabelBMFont::create("CREATOR IA", "goldFont.fnt");
    titleLabel->setScale(0.55f);
    titleLabel->setPosition({150, 235});
    m_mainLayer->addChild(titleLabel);

    auto descLabel = CCLabelBMFont::create("Describe your level", "bigFont.fnt");
    descLabel->setScale(0.28f);
    descLabel->setPosition({150, 208});
    descLabel->setOpacity(180);
    descLabel->setColor({220, 220, 220});
    m_mainLayer->addChild(descLabel);

    m_input = geode::TextInput::create(240, "Type here...", "chatFont.fnt");
    m_input->setPosition({150, 168});
    m_input->setCommonFilter(geode::CommonFilter::Any);
    DeleteTextLimit::apply(m_input);
    m_mainLayer->addChild(m_input);

    m_statusLabel = CCLabelBMFont::create("", "chatFont.fnt");
    m_statusLabel->setScale(0.45f);
    m_statusLabel->setPosition({150, 130});
    m_statusLabel->setOpacity(0);
    m_mainLayer->addChild(m_statusLabel);

    auto genSpr = ButtonSprite::create("Generate Level", "goldFont.fnt", "GJ_button_01.png", 0.9f);
    auto genBtn = CCMenuItemSpriteExtra::create(genSpr, this, menu_selector(IAMenu::onGenerate));
    genBtn->setPosition({150, 88});
    m_buttonMenu->setLayout(nullptr);
    m_buttonMenu->addChild(genBtn);

    auto feedSpr = ButtonSprite::create("Feedback", "goldFont.fnt", "GJ_button_02.png", 0.7f);
    auto feedBtn = CCMenuItemSpriteExtra::create(feedSpr, this, menu_selector(IAMenu::onFeedback));
    feedBtn->setPosition({150, 50});
    m_buttonMenu->addChild(feedBtn);

    auto plusSpr = CCSprite::createWithSpriteFrameName("GJ_plusBtn_001.png");
    m_plusBtn = CCMenuItemSpriteExtra::create(plusSpr, this, menu_selector(IAMenu::onPlusButton));
    m_plusBtn->setPosition({150, 18});
    m_plusBtn->setVisible(false);
    m_buttonMenu->addChild(m_plusBtn);

    return true;
}

void IAMenu::onGenerate(CCObject* sender) {
    std::string prompt = m_input->getString();
    if (m_statusLabel) {
        m_statusLabel->setString("Analyzing...");
        m_statusLabel->setColor({255, 220, 80});
        m_statusLabel->setOpacity(220);
    }
    auto ai = LevelCompleteAI();
    ai.process(m_editor, prompt);
    auto analyzer = PromptAnalyzer();
    analyzer.analyze(m_editor, prompt);
    Notification::create("Level generated!", NotificationIcon::Success)->show();
    this->onClose(nullptr);
}

void IAMenu::onFeedback(CCObject* sender) {
    m_feedbackPlusVisible = !m_feedbackPlusVisible;
    m_plusBtn->setVisible(m_feedbackPlusVisible);
}

void IAMenu::onPlusButton(CCObject* sender) {
    FeedbackMenu::create()->show();
}

void IAMenu::onClose(CCObject* sender) {
    geode::Popup::onClose(sender);
}

IAMenu* IAMenu::create(LevelEditorLayer* editor) {
    auto ret = new IAMenu();
    if (ret && ret->init(editor)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
