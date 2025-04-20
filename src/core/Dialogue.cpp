#include "Dialogue.h"
#include <stdexcept>
#include <fstream>
#include <iostream>
#include "../../assets/external/rapidjson/document.h" // Inclure RapidJSON
using namespace std;

using namespace rapidjson;

Dialogue::Dialogue() : currentDialogueIndex(0), currentCharIndex(0), isActive(false) {
    dialogues.clear();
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

void Dialogue::markCurrentDialogueAsRead() {
    if (static_cast<size_t>(currentDialogueIndex) < dialogues.size()) {
        dialogues.erase(dialogues.begin() + currentDialogueIndex);
    }
}

bool Dialogue::areAllDialoguesRead() const {
    return dialogues.empty();
}

void Dialogue::update() {
    if (isActive && static_cast<size_t>(currentDialogueIndex) < dialogues.size()) {
        if (static_cast<size_t>(currentCharIndex) < dialogues[currentDialogueIndex].length()) {
            currentCharIndex++;
            currentText = dialogues[currentDialogueIndex].substr(0, currentCharIndex);
        } else {
            // Le dialogue est terminé, on le marque comme lu
            markCurrentDialogueAsRead();
            isActive = false;
        }
    }
}

//---------------------TEST DE REGRESSION-----------------------

void Dialogue::testRegressionDialogue() {
    cout << "---------- Début des tests de régression pour Dialogue ----------" << endl;
    
    // Test 1: Initialisation
    cout << "Test 1: Initialisation..." << endl;
    Dialogue dialogue;
    assert(dialogue.getDialogueCount() == 0);
    cout << "Test 1 réussi" << endl;

    // Test 2: Ajout de dialogues
    cout << "Test 2: Ajout de dialogues..." << endl;
    dialogue.addDialogue("Bonjour");
    dialogue.addDialogue("Comment ça va ?");
    assert(dialogue.getDialogueCount() == 2);
    assert(dialogue.getDialogue(0) == "Bonjour");
    assert(dialogue.getDialogue(1) == "Comment ça va ?");
    cout << "Test 2 réussi" << endl;

    // Test 3: Suppression de dialogues
    cout << "Test 3: Suppression de dialogues..." << endl;
    dialogue.removeDialogue(0);
    assert(dialogue.getDialogueCount() == 1);
    assert(dialogue.getDialogue(0) == "Comment ça va ?");
    cout << "Test 3 réussi" << endl;

    // Test 4: Effacement de tous les dialogues
    cout << "Test 4: Effacement de tous les dialogues..." << endl;
    dialogue.clearDialogues();
    assert(dialogue.getDialogueCount() == 0);
    cout << "Test 4 réussi" << endl;

    // Test 5: Chargement depuis un fichier JSON
    cout << "Test 5: Chargement depuis un fichier JSON..." << endl;
    assert(dialogue.loadFromJson("assets/dialogues/dialogues.json", 1));
    assert(dialogue.getDialogueCount() > 0);
    cout << "Test 5 réussi" << endl;

    // Test 6: Accès hors limites
    cout << "Test 6: Accès hors limites..." << endl;
    try {
        dialogue.getDialogue(100);
        assert(false); // Ne devrait pas arriver ici
    } catch (const out_of_range&) {
        cout << "Test 6 réussi - Exception attendue" << endl;
    }

    // Test 7: Gestion des erreurs de fichier
    cout << "Test 7: Gestion des erreurs de fichier..." << endl;
    assert(!dialogue.loadFromJson("fichier_inexistant.json", 1));
    cout << "Test 7 réussi" << endl;

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}
