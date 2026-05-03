#pragma once
#include <string>
#include <Geode/Geode.hpp>
#include "LevelwinGenerator.hpp"
using namespace geode::prelude;

class PromptAnalyzer {
public:
    void analyze(LevelEditorLayer* editor, const std::string& userInput);
private:
    int similarityScore(const std::string& a, const std::string& b);
    std::string findBestMatch(const std::string& userInput);
};
