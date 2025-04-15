#include "Dialogue.h"
#include <stdexcept>
#include <fstream>
#include <iostream>
#include "../../assets/external/rapidjson/document.h" // Inclure RapidJSON

using namespace rapidjson;

Dialogue::Dialogue() {
    
}

Dialogue::~Dialogue() {
    
}

void Dialogue::addDialogue(const std::string &text) {
    dialogues.push_back(text);
}

void Dialogue::removeDialogue(int index) {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw std::out_of_range("Dialogue index out of range.");
    }
    dialogues.erase(dialogues.begin() + index);
}

std::string Dialogue::getDialogue(int index) const {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw std::out_of_range("Dialogue index out of range.");
    }
    return dialogues[index];
}

int Dialogue::getDialogueCount() const {
    return static_cast<int>(dialogues.size()); 
}

void Dialogue::clearDialogues() {
    dialogues.clear();
}

bool Dialogue::loadFromJson(const std::string &filename, int mapIndex) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier JSON " << filename << std::endl;
        return false;
    }

    std::string jsonContent((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    Document document;
    document.Parse(jsonContent.c_str());
    if (document.HasParseError()) {
        std::cerr << "Erreur : Impossible de parser le fichier JSON " << filename << std::endl;
        return false;
    }

    clearDialogues(); // Efface les dialogues existants

    std::string key = std::to_string(mapIndex);
    if (document.HasMember(key.c_str()) && document[key.c_str()].IsArray()) {
        const auto &dialogueArray = document[key.c_str()];
        for (SizeType i = 0; i < dialogueArray.Size(); ++i) {
            if (dialogueArray[i].IsString()) {
                dialogues.push_back(dialogueArray[i].GetString());
            }
        }
        return true;
    } else {
        std::cerr << "Erreur : Clé " << key << " introuvable dans le fichier JSON." << std::endl;
        return false;
    }
}
