//
// NPC.h
//

#ifndef ZOORK_NPC_H
#define ZOORK_NPC_H

#include "GameObject.h"
#include <vector>
#include <string>

class NPC : public GameObject {
public:
    NPC(const std::string& name, const std::string& description,
        std::vector<std::string> dialogueLines);

    std::string getNextDialogue();
    bool hasDialogue() const;

private:
    std::vector<std::string> dialogueLines;
    size_t dialogueIndex = 0;
};

#endif //ZOORK_NPC_H
