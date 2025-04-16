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

    void addDialogue(const std::string &text);

    void removeDialogue(int index);

    std::string getDialogue(int index) const;

    int getDialogueCount() const;

    void clearDialogues();

    bool loadFromJson(const std::string &filename, int mapIndex);

    void testRegressionDialogue();

};

#endif

