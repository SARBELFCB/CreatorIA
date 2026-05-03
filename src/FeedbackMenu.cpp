#include "FeedbackMenu.hpp"
#include "DeleteTextLimit.hpp"
#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>
#include <ctime>
using namespace geode::prelude;
using namespace geode::utils::web;

static void sendToDiscord(const std::string& message) {
    std::string escaped;
    for (char c : message) {
        if (c == '"')       escaped += "\\\"";
        else if (c == '\\') escaped += "\\\\";
        else if (c == '\n') escaped += "\\n";
        else                escaped += c;
    }

    std::string body = "{\"content\":\"" + escaped + "\"}";

    WebRequest req;
    req.header("Content-Type", "application/json");
    req.bodyString(body);
    req.postSync(
        "https://discord.com/api/webhooks/1500576585856716820/nFQKvNnCIr87aNnfm6R1MN5KsBF7fey-GZ9OkXk33nxupilrbyUrwHWxff1_UhPH0jeD"
    );
}

bool FeedbackMenu::init() {
    if (!geode::Popup::init(260, 180)) return false;

    auto titleLabel = CCLabelBMFont::create("FEEDBACK", "goldFont.fnt");
    titleLabel->setScale(0.5f);
    titleLabel->setPosition({130, 158});
    m_mainLayer->addChild(titleLabel);

    auto descLabel = CCLabelBMFont::create("Write your feedback:", "bigFont.fnt");
    descLabel->setScale(0.25f);
    descLabel->setPosition({130, 135});
    descLabel->setOpacity(180);
    descLabel->setColor({220, 220, 220});
    m_mainLayer->addChild(descLabel);

    m_input = geode::TextInput::create(220, "Type here...", "chatFont.fnt");
    m_input->setPosition({130, 100});
    m_input->setCommonFilter(geode::CommonFilter::Any);
    DeleteTextLimit::apply(m_input);
    m_mainLayer->addChild(m_input);

    auto btnSpr = ButtonSprite::create("Sent", "goldFont.fnt", "GJ_button_01.png", 0.8f);
    auto btn = CCMenuItemSpriteExtra::create(btnSpr, this, menu_selector(FeedbackMenu::onSent));
    btn->setPosition({130, 45});
    m_buttonMenu->setLayout(nullptr);
    m_buttonMenu->addChild(btn);

    return true;
}

void FeedbackMenu::onSent(CCObject* sender) {
    std::string text = m_input->getString();
    if (text.empty()) {
        Notification::create("Write something first!", NotificationIcon::Warning)->show();
        return;
    }

    std::string playerName = "Unknown";
    auto gm = GameManager::sharedState();
    if (gm) playerName = gm->m_playerName;

    std::time_t now = std::time(nullptr);
    char timeBuf[64];
    std::strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

    std::string message =
        "**Feedback** | "
        + std::string(timeBuf)
        + " | Player: **" + playerName + "**"
        + " | Message: " + text;

    sendToDiscord(message);
    Notification::create("Feedback sent!", NotificationIcon::Success)->show();
    this->onClose(nullptr);
}

void FeedbackMenu::onClose(CCObject* sender) {
    geode::Popup::onClose(sender);
}

FeedbackMenu* FeedbackMenu::create() {
    auto ret = new FeedbackMenu();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
