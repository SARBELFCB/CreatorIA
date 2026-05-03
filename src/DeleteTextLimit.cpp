#include "DeleteTextLimit.hpp"
using namespace geode::prelude;

void DeleteTextLimit::apply(CCTextInputNode* input) {
    if (!input) return;
    input->setMaxLabelLength(999);
}

void DeleteTextLimit::apply(geode::TextInput* input) {
    if (!input) return;
    input->setMaxCharCount(0);
}
