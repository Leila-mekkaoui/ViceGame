#include "Dialogue.h"
#include <stdexcept>
#include <fstream>
#include <iostream>
#include "../../assets/external/rapidjson/document.h" // Inclure RapidJSON
using namespace std;

using namespace rapidjson;

// constructeur de Dialogue
Dialogue::Dialogue() : currentDialogueIndex(0), currentCharIndex(0), isActive(false) {
    dialogues.clear();
}

// destructeur de Dialogue
Dialogue::~Dialogue() {
    
}

// ajoute un dialogue à la liste
void Dialogue::addDialogue(const string &text) {
    dialogues.push_back(text);
}

// supprime un dialogue de la liste
void Dialogue::removeDialogue(int index) {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw out_of_range("Dialogue index out of range.");
    }
    dialogues.erase(dialogues.begin() + index);
}

// récupère un dialogue par son indice
string Dialogue::getDialogue(int index) const {
    if (index < 0 || index >= static_cast<int>(dialogues.size())) { 
        throw out_of_range("Dialogue index out of range.");
    }
    return dialogues[index];
}

// récupère le nombre de dialogues
int Dialogue::getDialogueCount() const {
    return static_cast<int>(dialogues.size()); 
}

// efface tous les dialogues
void Dialogue::clearDialogues() {
    dialogues.clear();
}

// charge les dialogues depuis un fichier JSON
bool Dialogue::loadFromJson(const string &filename, int mapIndex) {
    ifstream file(filename);
    if (!file.is_open()) { // si le fichier n'est pas ouvert
        cerr << "Erreur : Impossible d'ouvrir le fichier JSON " << filename << endl;
        return false;
    }

    string jsonContent((istreambuf_iterator<char>(file)), istreambuf_iterator<char>()); // lit le contenu du fichier
    Document document; // crée un document
    document.Parse(jsonContent.c_str()); // parse le contenu du fichier
    if (document.HasParseError()) { // si le document n'a pas été parsé correctement
        cerr << "Erreur : Impossible de parser le fichier JSON " << filename << endl;
        return false;
    }

    clearDialogues(); // efface les dialogues existants

    string key = to_string(mapIndex); // convertit l'indice de la map en chaîne
    if (document.HasMember(key.c_str()) && document[key.c_str()].IsArray()) { // si le document a un membre avec l'indice de la map et que c'est un tableau
        const auto &dialogueArray = document[key.c_str()]; // récupère le tableau des dialogues
        for (SizeType i = 0; i < dialogueArray.Size(); ++i) { // parcourt le tableau
            if (dialogueArray[i].IsString()) { // si le membre est une chaîne
                dialogues.push_back(dialogueArray[i].GetString()); // ajoute le dialogue à la liste
            }
        }
        return true;
    } else {
        cerr << "Erreur : Clé " << key << " introuvable dans le fichier JSON." << endl; // si la clé n'est pas trouvée
        return false;
    }
}

// marque le dialogue actuel comme lu
void Dialogue::markCurrentDialogueAsRead() {
    if (static_cast<size_t>(currentDialogueIndex) < dialogues.size()) { // si l'indice du dialogue est inférieur à la taille de la liste
        dialogues.erase(dialogues.begin() + currentDialogueIndex); // supprime le dialogue de la liste
    }
}

// vérifie si tous les dialogues ont été lus
bool Dialogue::areAllDialoguesRead() const {
    return dialogues.empty(); // si la liste est vide
}

// met à jour le dialogue actuel
void Dialogue::update() {
    if (isActive && static_cast<size_t>(currentDialogueIndex) < dialogues.size()) { // si le dialogue est actif et l'indice du dialogue est inférieur à la taille de la liste
        if (static_cast<size_t>(currentCharIndex) < dialogues[currentDialogueIndex].length()) { // si l'indice du caractère est inférieur à la longueur du dialogue
            currentCharIndex++; // incrémente l'indice du caractère
            currentText = dialogues[currentDialogueIndex].substr(0, currentCharIndex); // met à jour le texte du dialogue
        } else {
            markCurrentDialogueAsRead(); // marque le dialogue comme lu
            isActive = false; // désactive le dialogue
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
