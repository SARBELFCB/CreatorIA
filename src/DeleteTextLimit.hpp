#pragma once
#include <Geode/Geode.hpp>
using namespace geode::prelude;

class DeleteTextLimit {
public:
    static void apply(CCTextInputNode* input);
    static void apply(geode::TextInput* input);
};
