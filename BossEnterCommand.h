//
// BossEnterCommand.h
// ZOOrk - Genshin Impact "Song of the Welkin Moon" themed boss encounter
//

#ifndef ZOORK_BOSSENTERCOMMAND_H
#define ZOORK_BOSSENTERCOMMAND_H

#include "Command.h"
#include <iostream>

class BossEnterCommand : public Command {
public:
    explicit BossEnterCommand(GameObject* g) : Command(g) {}

    void execute() override;

private:
    static bool battleCompleted;
};

#endif //ZOORK_BOSSENTERCOMMAND_H
