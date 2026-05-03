#ifndef LEVELGENERATOR_HPP
#define LEVELGENERATOR_HPP

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

class LevelGenerator {
public:
    void generate(LevelEditorLayer* editor);

private:
    void placeObject(LevelEditorLayer* editor, int id, float x, float y);
    void createBasicStructure(LevelEditorLayer* editor);
    void addRandomDecoration(LevelEditorLayer* editor);
};

#endif