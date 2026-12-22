//
// NPC.cpp
//

#include "NPC.h"

NPC::NPC(const std::string& name, const std::string& description,
         std::vector<std::string> dialogueLines)
    : GameObject(name, description), dialogueLines(std::move(dialogueLines)) {}

std::string NPC::getNextDialogue() {
    if (dialogueLines.empty()) {
        return "";
    }
    std::string line = dialogueLines[dialogueIndex];
    dialogueIndex = (dialogueIndex + 1) % dialogueLines.size();
    return line;
}

bool NPC::hasDialogue() const {
    return !dialogueLines.empty();
}
