#pragma once
#include <Geode/Geode.hpp>
#include <vector>
using namespace geode::prelude;

struct LevelObject {
    int id;
    float x;
    float y;
};

class ItsPossibleLevel {
public:
    void validate(LevelEditorLayer* editor);
private:
    std::vector<LevelObject> getObjects(LevelEditorLayer* editor);
    bool isSolid(int id);
    bool isKill(int id);
    bool canReach(const std::vector<LevelObject>& objects, float fromX, float fromY, float toX, float toY);
    void removeObject(LevelEditorLayer* editor, float x, float y);
};
