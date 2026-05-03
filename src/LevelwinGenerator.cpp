#include "LevelwinGenerator.hpp"
#include "CreateLevelPrompts.hpp"
using namespace geode::prelude;

void LevelwinGenerator::generateFromPrompt(LevelEditorLayer* editor, const std::string& prompt) {
    auto builder = CreateLevelPrompts();
    builder.buildFromPrompt(editor, prompt);
}
