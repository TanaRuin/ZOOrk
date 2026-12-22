#ifndef ZOORK_COMBATENGINE_H
#define ZOORK_COMBATENGINE_H

#include <vector>
#include <string>

enum class Difficulty { EASY, MEDIUM, HARD };
enum class Prohibition { NONE, IRIDESCENT_MOON, FROST_MOON, ETERNAL_MOON };

struct MoonReplicaShade {
    int hp = 30;
    bool isAlive() const { return hp > 0; }
    void takeDamage(int dmg) { hp -= dmg; if (hp < 0) hp = 0; }
};

class CombatEngine {
public:
    CombatEngine();
    void startCombat();

private:
    int bossHp;
    int bossMaxHp;
    Difficulty difficulty;
    Prohibition currentProhibition;
    int turnCount;
    int prohibitionInterval;
    bool countdownActive;
    int countdownTurns;
    std::vector<MoonReplicaShade> shades;
    bool combatOver;
    bool playerWon;

    Difficulty determineDifficulty();
    void displayCombatStatus();
    void playerTurn();
    void bossTurn();
    void rotateProhibition();
    void spawnShade();
    void handleCountdown();
    void handleVictory();
    void handleDefeat();
    bool checkProhibition(const std::string& action);
    void applyProhibitionPenalty();
};

#endif //ZOORK_COMBATENGINE_H
