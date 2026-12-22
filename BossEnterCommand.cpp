//
// BossEnterCommand.cpp
// ZOOrk - Genshin Impact "Song of the Welkin Moon" themed boss encounter
//

#include "BossEnterCommand.h"
#include "CombatEngine.h"

bool BossEnterCommand::battleCompleted = false;

void BossEnterCommand::execute() {
    if (!battleCompleted) {
        // Shortened Dottore narrative intro — the reveal moment
        std::cout << "\n";
        std::cout << "============================================================\n";
        std::cout << "              BOSS ENCOUNTER: IL DOTTORE\n";
        std::cout << "============================================================\n\n";
        std::cout << "The chamber erupts with blinding lunar energy as Dottore steps from the shadows.\n";
        std::cout << "\"Did you truly believe you could waltz through Nod-Krai unchallenged?\"\n";
        std::cout << "His segmented copies materialize from the moonlight, each grinning in unison.\n";
        std::cout << "\"The Trilune's power will birth a new god — one shaped by MY intellect!\"\n";
        std::cout << "He raises his hand and the arena seals shut. There is no escape.\n\n";

        // Trigger combat
        CombatEngine combat;
        combat.startCombat();

        // If startCombat() returns, the player has won (defeat causes exit internally)
        battleCompleted = true;

        std::cout << "\n";
        std::cout << "============================================================\n";
        std::cout << "The arena falls silent. Moonlight streams through cracks in the\n";
        std::cout << "shattered ceiling. Dottore's copies lie broken on the ground.\n";
        std::cout << "Peace has returned to Nod-Krai.\n";
        std::cout << "============================================================\n\n";
    } else {
        // Post-battle re-entry: peaceful aftermath
        std::cout << "\n";
        std::cout << "Dottore's Moon Reflection Arena\n";
        std::cout << "The shattered arena lies in ruins, bathed in gentle moonlight.\n";
        std::cout << "Fragments of Dottore's copies litter the ground like broken dolls.\n";
        std::cout << "The battle is over. Peace has returned to Nod-Krai.\n\n";
    }
}
