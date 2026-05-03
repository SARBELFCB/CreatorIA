#include "LevelCompleteAI.hpp"
#include "ItsPossibleLevel.hpp"
#include <cctype>
#include <sstream>
#include <algorithm>
using namespace geode::prelude;

static const float BLOCK   = 30.0f;
static const float START_X = 105.0f;
static const float FLOOR_Y = 105.0f;

std::string LevelCompleteAI::toLower(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c){ return std::tolower(c); });
    return r;
}

bool LevelCompleteAI::hasWord(const std::string& input, const std::string& word) {
    return toLower(input).find(word) != std::string::npos;
}

int LevelCompleteAI::extractNumber(const std::string& input, const std::string& afterWord) {
    std::string low = toLower(input);
    size_t pos = low.find(afterWord);
    if (pos == std::string::npos) return 1;
    size_t numStart = pos + afterWord.size();
    while (numStart < low.size() && (low[numStart] == ' ' || low[numStart] == '_')) numStart++;
    std::string numStr;
    while (numStart < low.size() && std::isdigit(low[numStart])) {
        numStr += low[numStart];
        numStart++;
    }
    if (numStr.empty()) {
        std::map<std::string,int> words = {
            {"un",1},{"uno",1},{"one",1},
            {"dos",2},{"two",2},
            {"tres",3},{"three",3},
            {"cuatro",4},{"four",4},
            {"cinco",5},{"five",5},
            {"seis",6},{"six",6},
            {"siete",7},{"seven",7},
            {"ocho",8},{"eight",8},
            {"nueve",9},{"nine",9},
            {"diez",10},{"ten",10}
        };
        std::istringstream ss(low.substr(numStart < low.size() ? numStart : low.size() - 1));
        std::string word;
        if (ss >> word) {
            auto it = words.find(word);
            if (it != words.end()) return it->second;
        }
        return 1;
    }
    return std::stoi(numStr);
}

void LevelCompleteAI::placeObject(LevelEditorLayer* editor, int id, float x, float y) {
    auto object = editor->createObject(id, {x, y}, true);
    if (object) {
        editor->m_objects->addObject(object);
        editor->addToSection(object);
    }
}

std::vector<KeywordAction> LevelCompleteAI::parseActions(const std::string& input) {
    std::vector<KeywordAction> actions;
    std::string low = toLower(input);

    struct Rule {
        std::vector<std::string> keywords;
        int objectID;
        float ox;
        float oy;
        std::string countTrigger;
    };

    std::vector<Rule> rules = {
        { {"bloque","block","solido","solid"},               1,   0,      0,      "bloque|block"    },
        { {"pincho","spike","punta","spikes"},               8,   0,      BLOCK,  "pincho|spike"    },
        { {"portal de nave","ship portal","nave","ship"},    11,  0,      30,     ""                },
        { {"portal cubo","cube portal","cubo","cube"},       12,  0,      30,     ""                },
        { {"portal rapido","speed portal","velocidad"},      45,  0,      30,     ""                },
        { {"salto","jump","orbe","orb"},                     84,  0,      BLOCK,  ""                },
        { {"plataforma","platform"},                         1,   0,      BLOCK,  "plataforma|platform"},
        { {"columna","column"},                              1,   0,      0,      "columna|column"  },
        { {"tunel","tunnel"},                                1,   0,      0,      ""                },
    };

    for (auto& rule : rules) {
        bool found = false;
        for (auto& kw : rule.keywords) {
            if (low.find(kw) != std::string::npos) {
                found = true;
                KeywordAction ka;
                ka.keyword  = kw;
                ka.objectID = rule.objectID;
                ka.offsetX  = rule.ox;
                ka.offsetY  = rule.oy;
                ka.count    = 1;
                if (!rule.countTrigger.empty()) {
                    std::istringstream ss(rule.countTrigger);
                    std::string trigger;
                    while (std::getline(ss, trigger, '|')) {
                        if (low.find(trigger) != std::string::npos) {
                            ka.count = extractNumber(input, trigger);
                            break;
                        }
                    }
                }
                actions.push_back(ka);
                break;
            }
        }
    }

    if (actions.empty()) {
        KeywordAction def;
        def.keyword  = "default";
        def.objectID = 1;
        def.offsetX  = 0;
        def.offsetY  = 0;
        def.count    = 10;
        actions.push_back(def);
    }

    return actions;
}

void LevelCompleteAI::buildFromActions(LevelEditorLayer* editor, const std::vector<KeywordAction>& actions) {
    float curX = START_X;

    for (int i = 0; i < (int)actions.size(); i++) {
        auto& a = actions[i];

        if (a.keyword == "tunel" || a.keyword == "tunnel") {
            for (int t = 0; t < 10; t++) {
                placeObject(editor, 1, curX + t * BLOCK, FLOOR_Y);
                placeObject(editor, 1, curX + t * BLOCK, FLOOR_Y + 4 * BLOCK);
            }
            curX += 10 * BLOCK;
            continue;
        }

        if (a.keyword == "columna" || a.keyword == "column") {
            int height = a.count > 1 ? a.count : 3;
            for (int h = 0; h < height; h++)
                placeObject(editor, 1, curX, FLOOR_Y + h * BLOCK);
            curX += 2 * BLOCK;
            continue;
        }

        if (a.keyword == "plataforma" || a.keyword == "platform") {
            int len = a.count > 1 ? a.count : 3;
            for (int p = 0; p < len; p++)
                placeObject(editor, a.objectID, curX + p * BLOCK, FLOOR_Y + BLOCK);
            curX += (len + 1) * BLOCK;
            continue;
        }

        for (int c = 0; c < a.count; c++) {
            placeObject(editor, a.objectID, curX + a.offsetX, FLOOR_Y + a.offsetY);
            placeObject(editor, 1, curX, FLOOR_Y);
            curX += BLOCK;
        }
        curX += BLOCK;
    }

    float endX = curX;
    for (float fx = START_X - BLOCK; fx <= endX + BLOCK; fx += BLOCK)
        placeObject(editor, 1, fx, FLOOR_Y - BLOCK);
}

void LevelCompleteAI::process(LevelEditorLayer* editor, const std::string& input) {
    std::string low = toLower(input);

    bool isLevelRequest =
        hasWord(low, "creame un nivel") ||
        hasWord(low, "crea un nivel")   ||
        hasWord(low, "create a level")  ||
        hasWord(low, "make a level")    ||
        hasWord(low, "creame una parte")||
        hasWord(low, "create a part")   ||
        hasWord(low, "make a part")     ||
        hasWord(low, "nivel con")       ||
        hasWord(low, "level with")      ||
        hasWord(low, "parte con")       ||
        hasWord(low, "part with");

    if (!isLevelRequest) {
        Notification::create("Try: 'Create a level with 3 blocks and a ship portal'", NotificationIcon::Info)->show();
        return;
    }

    auto actions = parseActions(input);
    buildFromActions(editor, actions);

    auto validator = ItsPossibleLevel();
    validator.validate(editor);
}
