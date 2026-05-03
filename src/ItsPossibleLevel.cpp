#include "ItsPossibleLevel.hpp"
#include <algorithm>
#include <cmath>
using namespace geode::prelude;

static const float BLOCK = 30.0f;
static const int   MAX_JUMP_H = 3;
static const int   MAX_JUMP_W = 3;

bool ItsPossibleLevel::isSolid(int id) {
    return id == 1 || id == 2 || id == 3 || id == 4;
}

bool ItsPossibleLevel::isKill(int id) {
    return id == 8 || id == 183 || id == 184 || id == 185;
}

std::vector<LevelObject> ItsPossibleLevel::getObjects(LevelEditorLayer* editor) {
    std::vector<LevelObject> result;
    auto arr = editor->m_objects;
    if (!arr) return result;
    for (int i = 0; i < arr->count(); i++) {
        auto obj = dynamic_cast<GameObject*>(arr->objectAtIndex(i));
        if (!obj) continue;
        LevelObject lo;
        lo.id = obj->m_objectID;
        lo.x  = obj->getPositionX();
        lo.y  = obj->getPositionY();
        result.push_back(lo);
    }
    return result;
}

bool ItsPossibleLevel::canReach(
    const std::vector<LevelObject>& objects,
    float fromX, float fromY,
    float toX,   float toY
) {
    float dx = toX - fromX;
    float dy = toY - fromY;

    if (dx <= 0 || dx > MAX_JUMP_W * BLOCK) return false;
    if (std::abs(dy) > MAX_JUMP_H * BLOCK)  return false;

    int steps = (int)(dx / BLOCK);
    for (int s = 1; s <= steps; s++) {
        float mx = fromX + s * BLOCK;
        float my = fromY + (dy / steps) * s;
        for (auto& o : objects) {
            if (isKill(o.id) &&
                std::abs(o.x - mx) < BLOCK * 0.8f &&
                std::abs(o.y - my) < BLOCK * 0.8f)
                return false;
            if (isSolid(o.id) &&
                std::abs(o.x - mx) < BLOCK * 0.6f &&
                o.y > my &&
                o.y < my + BLOCK)
                return false;
        }
    }
    return true;
}

void ItsPossibleLevel::removeObject(LevelEditorLayer* editor, float x, float y) {
    auto arr = editor->m_objects;
    if (!arr) return;
    for (int i = arr->count() - 1; i >= 0; i--) {
        auto obj = dynamic_cast<GameObject*>(arr->objectAtIndex(i));
        if (!obj) continue;
        if (std::abs(obj->getPositionX() - x) < BLOCK * 0.5f &&
            std::abs(obj->getPositionY() - y) < BLOCK * 0.5f) {
            arr->removeObjectAtIndex(i);
            editor->removeObject(obj, true);
            return;
        }
    }
}

void ItsPossibleLevel::validate(LevelEditorLayer* editor) {
    auto objects = getObjects(editor);

    float maxX = 0;
    for (auto& o : objects)
        if (o.x > maxX) maxX = o.x;

    float startX = 105.0f;
    float startY = 105.0f;

    std::vector<LevelObject> toRemove;

    for (auto& obstacle : objects) {
        if (!isKill(obstacle.id) && !isSolid(obstacle.id)) continue;

        bool blocksPath = false;

        for (int dy = -MAX_JUMP_H; dy <= MAX_JUMP_H && !blocksPath; dy++) {
            for (int dx = 1; dx <= MAX_JUMP_W && !blocksPath; dx++) {
                float fromX = obstacle.x - dx * BLOCK;
                float fromY = obstacle.y + dy * BLOCK;

                float floorFound = false;
                for (auto& o : objects) {
                    if (isSolid(o.id) &&
                        std::abs(o.x - fromX) < BLOCK * 0.6f &&
                        std::abs(o.y - (fromY - BLOCK)) < BLOCK * 0.6f) {
                        floorFound = true;
                        break;
                    }
                }
                if (!floorFound) continue;

                bool hasAnyLanding = false;
                for (int tx = 1; tx <= MAX_JUMP_W; tx++) {
                    for (int ty = -MAX_JUMP_H; ty <= MAX_JUMP_H; ty++) {
                        float landX = fromX + tx * BLOCK;
                        float landY = fromY + ty * BLOCK;

                        if (landX <= obstacle.x) continue;

                        bool landingHasFloor = false;
                        for (auto& o : objects) {
                            if (isSolid(o.id) &&
                                std::abs(o.x - landX) < BLOCK * 0.6f &&
                                std::abs(o.y - (landY - BLOCK)) < BLOCK * 0.6f) {
                                landingHasFloor = true;
                                break;
                            }
                        }
                        if (!landingHasFloor) continue;

                        if (canReach(objects, fromX, fromY, landX, landY)) {
                            hasAnyLanding = true;
                            break;
                        }
                    }
                    if (hasAnyLanding) break;
                }

                if (!hasAnyLanding) blocksPath = true;
            }
        }

        if (blocksPath) toRemove.push_back(obstacle);
    }

    for (auto& obj : toRemove)
        removeObject(editor, obj.x, obj.y);

    if (!toRemove.empty()) {
        std::string msg = "Removed " + std::to_string(toRemove.size()) + " impossible obstacles";
        Notification::create(msg.c_str(), NotificationIcon::Warning)->show();
    } else {
        Notification::create("Level is passable!", NotificationIcon::Success)->show();
    }
}
