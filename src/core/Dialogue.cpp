#include "Dialogue.h"
#include <stdexcept>
#include <fstream>
#include <iostream>
#include "../../assets/external/rapidjson/document.h" // Inclure RapidJSON
using namespace std;

using namespace rapidjson;

Dialogue::Dialogue() {
    
}

Dialogue::~Dialogue() {
    
}

void Dialogue::addDialogue(const string &text) {
    dialogues.push_back(text);
}

void Dialogue::removeDialogue(int index) {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw out_of_range("Dialogue index out of range.");
    }
    dialogues.erase(dialogues.begin() + index);
}

string Dialogue::getDialogue(int index) const {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw out_of_range("Dialogue index out of range.");
    }
    return dialogues[index];
}

int Dialogue::getDialogueCount() const {
    return static_cast<int>(dialogues.size()); 
}

void Dialogue::clearDialogues() {
    dialogues.clear();
}

bool Dialogue::loadFromJson(const string &filename, int mapIndex) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Erreur : Impossible d'ouvrir le fichier JSON " << filename << endl;
        return false;
    }

    string jsonContent((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    Document document;
    document.Parse(jsonContent.c_str());
    if (document.HasParseError()) {
        cerr << "Erreur : Impossible de parser le fichier JSON " << filename << endl;
        return false;
    }

    clearDialogues(); // Efface les dialogues existants

    string key = to_string(mapIndex);
    if (document.HasMember(key.c_str()) && document[key.c_str()].IsArray()) {
        const auto &dialogueArray = document[key.c_str()];
        for (SizeType i = 0; i < dialogueArray.Size(); ++i) {
            if (dialogueArray[i].IsString()) {
                dialogues.push_back(dialogueArray[i].GetString());
            }
        }
        return true;
    } else {
        cerr << "Erreur : Clé " << key << " introuvable dans le fichier JSON." << endl;
        return false;
    }
}

//---------------------TEST DE REGRESSION-----------------------

void Dialogue::testRegressionDialogue() {
    cout << "=== Début des tests de régression de Dialogue ===" << endl;

    // Test initialisation
    cout << "Test initialisation : ";
    Dialogue dialogue;
    if (dialogue.getDialogueCount() == 0) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur à l'initialisation" << endl;
    }

    // Test ajout de dialogue
    cout << "Test ajout de dialogue : ";
    dialogue.addDialogue("Bonjour");
    dialogue.addDialogue("Comment ça va ?");
    if (dialogue.getDialogueCount() == 2 && dialogue.getDialogue(0) == "Bonjour" && dialogue.getDialogue(1) == "Comment ça va ?") {
        cout << "OK" << endl;
    } else {
        cout << "Erreur ajout de dialogue" << endl;
    }

    // Test suppression de dialogue
    cout << "Test suppression de dialogue : ";
    dialogue.removeDialogue(0);
    if (dialogue.getDialogueCount() == 1 && dialogue.getDialogue(0) == "Comment ça va ?") {
        cout << "OK" << endl;
    } else {
        cout << "Erreur suppression de dialogue" << endl;
    }

    // Test effacement de tous les dialogues
    cout << "Test effacement de tous les dialogues : ";
    dialogue.clearDialogues();
    if (dialogue.getDialogueCount() == 0) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur effacement de tous les dialogues" << endl;
    }

    // Test chargement depuis un fichier JSON
    cout << "Test chargement depuis un fichier JSON : ";
    if (dialogue.loadFromJson("../../assets/dialogues.json", 1)) {
        if (dialogue.getDialogueCount() > 0) {
            cout << "OK" << endl;
        } else {
            cout << "Erreur chargement depuis un fichier JSON (aucun dialogue chargé)" << endl;
        }
    } else {
        cout << "Erreur chargement depuis un fichier JSON (échec de la lecture)" << endl;
    }

    // Test accès hors limites
    cout << "Test accès hors limites : ";
    try {
        dialogue.getDialogue(100);
        cout << "Erreur (aucune exception levée)" << endl;
    } catch (const out_of_range &) {
        cout << "OK" << endl;
    }

    cout << "=== Fin des tests de régression de Dialogue ===" << endl;
}
