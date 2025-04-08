#include "Dialogue.h"
#include <stdexcept>

Dialogue::Dialogue() {
    // No initialization needed
}

Dialogue::~Dialogue() {
    // No dynamic memory to clean up
}

void Dialogue::addDialogue(const std::string &text) {
    dialogues.push_back(text);
}

void Dialogue::removeDialogue(int index) {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { // Cast size() to int
        throw std::out_of_range("Dialogue index out of range.");
    }
    dialogues.erase(dialogues.begin() + index);
}

std::string Dialogue::getDialogue(int index) const {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { // Cast size() to int
        throw std::out_of_range("Dialogue index out of range.");
    }
    return dialogues[index];
}

int Dialogue::getDialogueCount() const {
    return static_cast<int>(dialogues.size()); // Cast size() to int
}

void Dialogue::clearDialogues() {
    dialogues.clear();
}
