#pragma once
#include <Geode/Geode.hpp>
#include <string>
using namespace geode::prelude;

class FeedbackMenu : public geode::Popup {
protected:
    geode::TextInput* m_input;
    bool init();
    void onSent(CCObject* sender);
    void onClose(CCObject* sender) override;
public:
    static FeedbackMenu* create();
};
