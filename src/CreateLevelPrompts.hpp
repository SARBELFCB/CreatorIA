#pragma once
#include <Geode/Geode.hpp>
#include <string>
using namespace geode::prelude;

class CreateLevelPrompts {
public:
    void buildFromPrompt(LevelEditorLayer* editor, const std::string& prompt);
private:
    void placeObject(LevelEditorLayer* editor, int id, float x, float y);
};
