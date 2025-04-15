#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <string>
#include <vector>

class Dialogue {
private:
    std::vector<std::string> dialogues; // Vector to store dialogues

public:
    Dialogue();
    ~Dialogue();

    // Add a dialogue
    void addDialogue(const std::string &text);

    // Remove a dialogue by its index
    void removeDialogue(int index);

    // Get a dialogue by its index
    std::string getDialogue(int index) const;

    // Get the total number of dialogues
    int getDialogueCount() const;

    // Clear all dialogues
    void clearDialogues();

    // Load dialogues from a JSON file for a specific map index
    bool loadFromJson(const std::string &filename, int mapIndex);
};

#endif

