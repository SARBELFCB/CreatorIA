#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <vector>
using namespace geode::prelude;

struct KeywordAction {
    std::string keyword;
    int objectID;
    float offsetX;
    float offsetY;
    int count;
};

class LevelCompleteAI {
public:
    void process(LevelEditorLayer* editor, const std::string& input);
private:
    std::string toLower(const std::string& s);
    int extractNumber(const std::string& input, const std::string& afterWord);
    bool hasWord(const std::string& input, const std::string& word);
    void placeObject(LevelEditorLayer* editor, int id, float x, float y);
    std::vector<KeywordAction> parseActions(const std::string& input);
    void buildFromActions(LevelEditorLayer* editor, const std::vector<KeywordAction>& actions);
};
