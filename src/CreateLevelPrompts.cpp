#include "CreateLevelPrompts.hpp"
#include <cstdlib>
#include <cmath>
using namespace geode::prelude;

void CreateLevelPrompts::placeObject(LevelEditorLayer* editor, int id, float x, float y) {
    auto object = editor->createObject(id, {x, y}, true);
    if (object) {
        editor->m_objects->addObject(object);
        editor->addToSection(object);
    }
}

void CreateLevelPrompts::buildFromPrompt(LevelEditorLayer* editor, const std::string& prompt) {
    auto p = prompt;
    for (auto& c : p) c = std::tolower(c);

    bool isStaircase   = p.find("escalera")   != std::string::npos || p.find("staircase")  != std::string::npos;
    bool isZigzag      = p.find("zigzag")      != std::string::npos;
    bool isTunnel      = p.find("tunel")       != std::string::npos || p.find("tunnel")     != std::string::npos;
    bool isGaps        = p.find("hueco")       != std::string::npos || p.find("gap")        != std::string::npos;
    bool isSpikes      = p.find("pincho")      != std::string::npos || p.find("spike")      != std::string::npos;
    bool isColumns     = p.find("columna")     != std::string::npos || p.find("column")     != std::string::npos;
    bool isShip        = p.find("nave")        != std::string::npos || p.find("ship")       != std::string::npos || p.find("fly")  != std::string::npos;
    bool isWave        = p.find("ola")         != std::string::npos || p.find("wave")       != std::string::npos;
    bool isFast        = p.find("rapido")      != std::string::npos || p.find("fast")       != std::string::npos || p.find("speed") != std::string::npos;
    bool isDual        = p.find("doble")       != std::string::npos || p.find("dual")       != std::string::npos;
    bool isRamp        = p.find("rampa")       != std::string::npos || p.find("ramp")       != std::string::npos;
    bool isPrecision   = p.find("precision")   != std::string::npos || p.find("precise")    != std::string::npos;
    bool isCeiling     = p.find("techo")       != std::string::npos || p.find("ceiling")    != std::string::npos;
    bool isAlternating = p.find("alternado")   != std::string::npos || p.find("alternating")!= std::string::npos;
    bool isDense       = p.find("denso")       != std::string::npos || p.find("dense")      != std::string::npos;
    bool isLong        = p.find("largo")       != std::string::npos || p.find("long")       != std::string::npos;
    bool isShort       = p.find("corto")       != std::string::npos || p.find("short")      != std::string::npos;
    bool isInvisible   = p.find("invisible")   != std::string::npos;
    bool isSymmetric   = p.find("simetrico")   != std::string::npos || p.find("symmetric")  != std::string::npos;
    bool isCheckerboard= p.find("ajedrez")     != std::string::npos || p.find("checkerboard")!=std::string::npos;
    bool isArch        = p.find("arco")        != std::string::npos || p.find("arch")       != std::string::npos;
    bool isDescending  = p.find("descend")     != std::string::npos || p.find("bajada")     != std::string::npos;
    bool isMinimal     = p.find("minimal")     != std::string::npos || p.find("minimo")     != std::string::npos;

    // 30 segundos a velocidad normal = ~300 bloques de distancia
    // Cada bloque mide 30 unidades en el editor
    const float START_X  = 105.0f;
    const float FLOOR_Y  = 105.0f;
    const float CEIL_Y   = 285.0f;
    const float STEP     = 30.0f;
    const int   BLOCKS   = 100;

    // Suelo base siempre
    for (int i = 0; i < BLOCKS + 10; i++)
        placeObject(editor, 1, START_X + i * STEP, FLOOR_Y - STEP);

    if (isShip) {
        // Portal de nave al inicio
        placeObject(editor, 11, START_X, FLOOR_Y + 30);
        // Techo y suelo con huecos variables
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, CEIL_Y);
            if (i % 6 != 3 && i % 6 != 4)
                placeObject(editor, 1, x, FLOOR_Y - STEP);
            if (i % 8 == 0 && i > 0)
                placeObject(editor, 8, x, FLOOR_Y);
        }
    }
    else if (isStaircase && !isDescending) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            float y = FLOOR_Y + (i % 8) * 15.0f;
            placeObject(editor, 1, x, y);
            if (i % 4 == 3)
                placeObject(editor, 8, x + STEP, FLOOR_Y);
        }
    }
    else if (isDescending || (isStaircase && isDescending)) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            float y = FLOOR_Y + (7 - i % 8) * 15.0f;
            placeObject(editor, 1, x, y);
            if (i % 5 == 0 && i > 0)
                placeObject(editor, 8, x, FLOOR_Y);
        }
    }
    else if (isZigzag) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            float y = (i % 2 == 0) ? FLOOR_Y : FLOOR_Y + 60.0f;
            placeObject(editor, 1, x, y);
            if (i % 3 == 2)
                placeObject(editor, 8, x, FLOOR_Y - STEP + 15);
        }
    }
    else if (isTunnel) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            float gap = (isFast || isDense) ? 60.0f : 90.0f;
            placeObject(editor, 1, x, CEIL_Y - gap);
            if (i % 5 != 2)
                placeObject(editor, 1, x, FLOOR_Y);
            if (i % 7 == 0 && i > 0)
                placeObject(editor, 8, x, FLOOR_Y + STEP);
        }
    }
    else if (isGaps) {
        int gapSize = isLong ? 4 : (isShort ? 1 : 2);
        int counter = 0;
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            if (counter < gapSize) {
                counter++;
            } else {
                placeObject(editor, 1, x, FLOOR_Y);
                if (i % 3 == 0)
                    placeObject(editor, 8, x, FLOOR_Y + STEP);
                if (counter >= gapSize + 3) counter = 0;
                else counter++;
            }
        }
    }
    else if (isSpikes) {
        int spacing = isPrecision ? 2 : (isDense ? 1 : 3);
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            if (i % spacing == 0)
                placeObject(editor, 8, x, FLOOR_Y + STEP);
            if (isCeiling && i % (spacing + 1) == 0)
                placeObject(editor, 8, x, CEIL_Y - STEP);
        }
    }
    else if (isColumns) {
        int colSpacing = isDense ? 2 : 4;
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            if (i % colSpacing == 0 && i > 0) {
                int height = 2 + rand() % 4;
                for (int h = 1; h <= height; h++)
                    placeObject(editor, 1, x, FLOOR_Y + h * STEP);
            }
        }
    }
    else if (isRamp) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            int phase = i / 20;
            float y = FLOOR_Y + (phase % 2 == 0 ? i % 20 : 19 - i % 20) * 10.0f;
            placeObject(editor, 1, x, y);
            if (i % 6 == 5)
                placeObject(editor, 8, x + STEP, FLOOR_Y);
        }
    }
    else if (isAlternating) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            if (i % 2 == 0)
                placeObject(editor, 8, x, FLOOR_Y + STEP);
            else if (isCeiling)
                placeObject(editor, 8, x, CEIL_Y - STEP);
        }
    }
    else if (isCheckerboard) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            for (int row = 0; row < 4; row++) {
                if ((i + row) % 2 == 0)
                    placeObject(editor, 8, x, FLOOR_Y + STEP + row * STEP);
            }
        }
    }
    else if (isArch) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            int archPos = i % 20;
            float height = std::sin(archPos * 3.14159f / 20.0f) * 60.0f;
            placeObject(editor, 1, x, FLOOR_Y);
            if (archPos == 0 || archPos == 19)
                for (int h = 1; h <= 3; h++)
                    placeObject(editor, 1, x, FLOOR_Y + h * STEP);
            if (i % 8 == 4)
                placeObject(editor, 8, x, FLOOR_Y + STEP);
        }
    }
    else if (isSymmetric) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            if (i % 4 == 0 && i > 0) {
                placeObject(editor, 8, x, FLOOR_Y + STEP);
                placeObject(editor, 8, x, CEIL_Y - STEP);
            }
        }
    }
    else if (isPrecision) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            if (i % 3 != 1)
                placeObject(editor, 1, x, FLOOR_Y);
            if (i % 3 == 0)
                placeObject(editor, 8, x + STEP, FLOOR_Y + STEP);
            if (i % 5 == 4)
                placeObject(editor, 8, x, FLOOR_Y);
        }
    }
    else if (isMinimal) {
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            if (i % 4 != 3)
                placeObject(editor, 1, x, FLOOR_Y);
            if (i % 8 == 7)
                placeObject(editor, 8, x + STEP, FLOOR_Y + STEP);
        }
    }
    else {
        // Default: nivel balanceado con variedad
        for (int i = 0; i < BLOCKS; i++) {
            float x = START_X + i * STEP;
            placeObject(editor, 1, x, FLOOR_Y);
            if (i % 5 == 0 && i > 0)
                placeObject(editor, 8, x, FLOOR_Y + STEP);
            if (i % 10 == 5) {
                placeObject(editor, 1, x, FLOOR_Y + STEP);
                placeObject(editor, 1, x, FLOOR_Y + STEP * 2);
            }
        }
    }

    // Si es rapido, agrega portal de velocidad al inicio
    if (isFast)
        placeObject(editor, 45, START_X + STEP, FLOOR_Y + 30);
}
