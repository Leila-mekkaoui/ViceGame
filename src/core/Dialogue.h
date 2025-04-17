#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <string>
#include <vector>

class Dialogue {
private:
    std::vector<std::string> dialogues; /**< @brief Vecteur pour stocker les dialogues */

public:
    /**
     * @brief Constructeur par défaut de Dialogue
     */
    Dialogue();

    /**
     * @brief Destructeur de Dialogue
     */
    ~Dialogue();

    /**
     * @brief Ajoute un dialogue à la liste
     * @param text Le texte du dialogue à ajouter
     */
    void addDialogue(const std::string &text);

    /**
     * @brief Supprime un dialogue de la liste
     * @param index L'indice du dialogue à supprimer
     */
    void removeDialogue(int index);

    /**
     * @brief Récupère un dialogue par son indice
     * @param index L'indice du dialogue à récupérer
     * @return Le texte du dialogue à l'indice spécifié
     */
    std::string getDialogue(int index) const;

    /**
     * @brief Obtient le nombre total de dialogues
     * @return Le nombre de dialogues
     */
    int getDialogueCount() const;

    /**
     * @brief Efface tous les dialogues de la liste
     */
    void clearDialogues();

    /**
     * @brief Charge les dialogues depuis un fichier JSON
     * @param filename Le nom du fichier JSON
     * @param mapIndex L'indice de la carte pour laquelle charger les dialogues
     * @return true si le chargement a réussi, false sinon
     */
    bool loadFromJson(const std::string &filename, int mapIndex);

    /**
     * @brief Effectue un test de régression sur la classe Dialogue
     */
    void static testRegressionDialogue();

};

#endif

