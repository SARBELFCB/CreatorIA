#pragma once
#include <Geode/Geode.hpp>
#include <string>
using namespace geode::prelude;

class LevelwinGenerator {
public:
    void generateFromPrompt(LevelEditorLayer* editor, const std::string& prompt);
};
