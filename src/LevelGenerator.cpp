#include "LevelGenerator.hpp"

using namespace geode::prelude;

void LevelGenerator::generate(LevelEditorLayer* editor) {
    this->createBasicStructure(editor);
    this->addRandomDecoration(editor);
}

void LevelGenerator::placeObject(LevelEditorLayer* editor, int id, float x, float y) {
    auto object = editor->createObject(id, {x, y}, true);
    if (object) {
        editor->m_objects->addObject(object);
        editor->addToSection(object);
    }
}

void LevelGenerator::createBasicStructure(LevelEditorLayer* editor) {
    for (int i = 0; i < 50; i++) {
        float x = 105.0f + (i * 30.0f);
        float y = 105.0f;
        
        this->placeObject(editor, 1, x, y);

        if (i % 5 == 0 && i > 0) {
            this->placeObject(editor, 8, x, y + 30.0f);
        }
    }
}

void LevelGenerator::addRandomDecoration(LevelEditorLayer* editor) {
    for (int i = 0; i < 20; i++) {
        float x = 150.0f + (rand() % 1000);
        float y = 135.0f;
        
        this->placeObject(editor, 44, x, y);
    }
}