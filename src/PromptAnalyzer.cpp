#include "PromptAnalyzer.hpp"
#include "Prompts.hpp"
#include "LevelwinGenerator.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

static std::vector<std::string> splitWords(const std::string& s) {
    std::vector<std::string> words;
    std::istringstream ss(s);
    std::string word;
    while (ss >> word) words.push_back(toLower(word));
    return words;
}

int PromptAnalyzer::similarityScore(const std::string& input, const std::string& candidate) {
    auto inputWords = splitWords(input);
    auto candidateWords = splitWords(candidate);
    int score = 0;
    for (auto& w : inputWords)
        for (auto& c : candidateWords)
            if (w == c) score++;
    return score;
}

std::string PromptAnalyzer::findBestMatch(const std::string& userInput) {
    std::vector<std::string> all;
    all.insert(all.end(), promptsES.begin(), promptsES.end());
    all.insert(all.end(), promptsEN.begin(), promptsEN.end());

    std::string best = all[0];
    int bestScore = -1;

    for (auto& prompt : all) {
        int score = similarityScore(userInput, prompt);
        if (score > bestScore) {
            bestScore = score;
            best = prompt;
        }
    }
    return best;
}

void PromptAnalyzer::analyze(LevelEditorLayer* editor, const std::string& userInput) {
    std::string matched = findBestMatch(userInput);
    auto generator = LevelwinGenerator();
    generator.generateFromPrompt(editor, matched);
}
