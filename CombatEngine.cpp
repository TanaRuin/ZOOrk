#include "CombatEngine.h"
#include "Player.h"
#include "StringUtils.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

CombatEngine::CombatEngine()
    : bossHp(150), bossMaxHp(150), difficulty(Difficulty::HARD),
      currentProhibition(Prohibition::NONE), turnCount(0),
      prohibitionInterval(2), countdownActive(false), countdownTurns(0),
      combatOver(false), playerWon(false) {}

Difficulty CombatEngine::determineDifficulty() {
    Player* player = Player::instance();
    std::vector<Item*> inv = player->getInventory();

    auto hasItem = [&](const std::string& name) -> bool {
        for (auto* item : inv) {
            if (StringUtils::toLower(item->getName()) == StringUtils::toLower(name))
                return true;
        }
        return false;
    };

    bool hasMoonMarrow = hasItem("Moon Marrow Shard");
    bool hasFrostmoon = hasItem("Frostmoon Talisman");
    bool hasColumbina = hasItem("Columbina's Feather");
    bool hasAbyssal = hasItem("Abyssal Core Fragment");
    bool hasHyperborean = hasItem("Hyperborean Key");

    if (hasMoonMarrow && hasFrostmoon && hasColumbina && hasAbyssal && hasHyperborean) {
        return Difficulty::EASY;
    } else if (hasHyperborean) {
        return Difficulty::MEDIUM;
    } else {
        return Difficulty::HARD;
    }
}

void CombatEngine::startCombat() {
    srand(static_cast<unsigned>(time(nullptr)));

    difficulty = determineDifficulty();

    if (difficulty == Difficulty::EASY) {
        bossMaxHp = 100;
        bossHp = 100;
        prohibitionInterval = 3;
        std::cout << "\n============================================" << std::endl;
        std::cout << "  BOSS FIGHT: The Trilune Sovereign" << std::endl;
        std::cout << "  Difficulty: EASY" << std::endl;
        std::cout << "============================================" << std::endl;
        std::cout << "\nYour allies join the fight!" << std::endl;
        std::cout << "The Wanderer stands beside you, anemo swirling." << std::endl;
        std::cout << "Columbina hums a protective melody." << std::endl;
        std::cout << "Together, you face the Trilune Sovereign.\n" << std::endl;
    } else if (difficulty == Difficulty::MEDIUM) {
        bossMaxHp = 150;
        bossHp = 150;
        prohibitionInterval = 2;
        std::cout << "\n============================================" << std::endl;
        std::cout << "  BOSS FIGHT: The Trilune Sovereign" << std::endl;
        std::cout << "  Difficulty: MEDIUM" << std::endl;
        std::cout << "============================================" << std::endl;
        std::cout << "\nYou hold the Hyperborean Key. It pulses with power." << std::endl;
        std::cout << "The Trilune Sovereign regards you warily.\n" << std::endl;
    } else {
        bossMaxHp = 150;
        bossHp = 150;
        prohibitionInterval = 2;
        std::cout << "\n============================================" << std::endl;
        std::cout << "  BOSS FIGHT: The Trilune Sovereign" << std::endl;
        std::cout << "  Difficulty: HARD" << std::endl;
        std::cout << "============================================" << std::endl;
        std::cout << "\nYou face the Trilune Sovereign unprepared." << std::endl;
        std::cout << "Its three moons orbit menacingly.\n" << std::endl;
    }

    combatOver = false;
    playerWon = false;
    turnCount = 0;
    currentProhibition = Prohibition::NONE;
    countdownActive = false;
    countdownTurns = 0;
    shades.clear();

    while (!combatOver) {
        rotateProhibition();
        handleCountdown();
        if (combatOver) break;
        displayCombatStatus();
        playerTurn();
        if (combatOver) break;
        spawnShade();
        if (bossHp <= 0) { handleVictory(); break; }
        bossTurn();
        if (combatOver) break;
        turnCount++;
    }

    if (!playerWon) {
        handleDefeat();
    }
}

void CombatEngine::displayCombatStatus() {
    std::string prohibName;
    switch (currentProhibition) {
        case Prohibition::NONE: prohibName = "None"; break;
        case Prohibition::IRIDESCENT_MOON: prohibName = "Iridescent Moon (blocks ATTACK)"; break;
        case Prohibition::FROST_MOON: prohibName = "Frost Moon (blocks USE)"; break;
        case Prohibition::ETERNAL_MOON: prohibName = "Eternal Moon (blocks DEFEND)"; break;
    }

    int aliveShades = 0;
    for (const auto& shade : shades) {
        if (shade.isAlive()) aliveShades++;
    }

    Player* player = Player::instance();
    std::cout << "\n--------------------------------------------" << std::endl;
    std::cout << "  Player HP: " << player->getHp() << "/" << player->getMaxHp() << std::endl;
    std::cout << "  Boss HP:   " << bossHp << "/" << bossMaxHp << std::endl;
    std::cout << "  Prohibition: " << prohibName << std::endl;
    std::cout << "  Turn: " << turnCount << std::endl;
    if (aliveShades > 0) {
        std::cout << "  Active Shades: " << aliveShades << std::endl;
    }
    if (countdownActive) {
        std::cout << "  !! COUNTDOWN: " << countdownTurns << " turns remaining !!" << std::endl;
    }
    std::cout << "--------------------------------------------\n" << std::endl;
}

void CombatEngine::playerTurn() {
    Player* player = Player::instance();
    player->setDefending(false);

    while (true) {
        std::cout << "Actions: [attack] [defend] [use <item>] [status]" << std::endl;
        std::cout << "> ";
        std::string input;
        std::getline(std::cin, input);

        // Convert input to lowercase for comparison
        std::string lowerInput = StringUtils::toLower(input);

        if (lowerInput == "status") {
            displayCombatStatus();
            continue; // don't end turn
        }

        if (lowerInput == "attack") {
            if (checkProhibition("attack")) {
                applyProhibitionPenalty();
                return;
            }
            // Attack first alive shade, or boss if no shades
            bool hitShade = false;
            for (auto& shade : shades) {
                if (shade.isAlive()) {
                    shade.takeDamage(20);
                    std::cout << "You strike the Moon Replica Shade for 20 damage!";
                    if (!shade.isAlive()) {
                        std::cout << " It dissipates!";
                    }
                    std::cout << std::endl;
                    hitShade = true;
                    break;
                }
            }
            if (!hitShade) {
                bossHp -= 20;
                if (bossHp < 0) bossHp = 0;
                std::cout << "You strike the Trilune Sovereign for 20 damage!" << std::endl;
            }
            return;
        }

        if (lowerInput == "defend") {
            if (checkProhibition("defend")) {
                applyProhibitionPenalty();
                return;
            }
            player->setDefending(true);
            std::cout << "You brace yourself for the next attack. (Damage reduced by 50%)" << std::endl;
            return;
        }

        if (lowerInput.substr(0, 4) == "use ") {
            if (checkProhibition("use")) {
                applyProhibitionPenalty();
                return;
            }
            std::string itemName = input.substr(4);
            // Trim leading spaces
            while (!itemName.empty() && itemName[0] == ' ') {
                itemName = itemName.substr(1);
            }

            std::string lowerItemName = StringUtils::toLower(itemName);

            if (lowerItemName == "hyperborean key" && countdownActive) {
                // Check if player actually has it
                Item* key = player->getItem("Hyperborean Key");
                if (key) {
                    bossHp -= 50;
                    if (bossHp < 0) bossHp = 0;
                    countdownActive = false;
                    std::cout << "You thrust the Hyperborean Key into the false sky!" << std::endl;
                    std::cout << "The countdown shatters! 50 damage to the Trilune Sovereign!" << std::endl;
                } else {
                    std::cout << "You don't have the Hyperborean Key!" << std::endl;
                }
                return;
            }

            // Other item use: heal 20 HP
            Item* item = player->getItem(itemName);
            if (item) {
                player->heal(20);
                std::cout << "You use " << item->getName() << " and recover 20 HP!" << std::endl;
            } else {
                std::cout << "You don't have that item!" << std::endl;
            }
            return;
        }

        std::cout << "Unknown action. Try: attack, defend, use <item>, or status." << std::endl;
    }
}

void CombatEngine::bossTurn() {
    Player* player = Player::instance();
    int damage = 15 + (rand() % 11); // 15-25 damage
    std::cout << "The Trilune Sovereign unleashes a lunar blast for " << damage << " damage!" << std::endl;
    player->takeDamage(damage);
    if (!player->isAlive()) {
        std::cout << "You collapse under the Sovereign's power..." << std::endl;
        combatOver = true;
        playerWon = false;
    }
}

void CombatEngine::rotateProhibition() {
    if (turnCount > 0 && turnCount % prohibitionInterval == 0) {
        switch (currentProhibition) {
            case Prohibition::NONE:
                currentProhibition = Prohibition::IRIDESCENT_MOON;
                break;
            case Prohibition::IRIDESCENT_MOON:
                currentProhibition = Prohibition::FROST_MOON;
                break;
            case Prohibition::FROST_MOON:
                currentProhibition = Prohibition::ETERNAL_MOON;
                break;
            case Prohibition::ETERNAL_MOON:
                currentProhibition = Prohibition::IRIDESCENT_MOON;
                break;
        }
        std::cout << "\n*** PROHIBITION SHIFT ***" << std::endl;
        switch (currentProhibition) {
            case Prohibition::IRIDESCENT_MOON:
                std::cout << "The Iridescent Moon rises! ATTACK is forbidden!" << std::endl;
                break;
            case Prohibition::FROST_MOON:
                std::cout << "The Frost Moon rises! USE is forbidden!" << std::endl;
                break;
            case Prohibition::ETERNAL_MOON:
                std::cout << "The Eternal Moon rises! DEFEND is forbidden!" << std::endl;
                break;
            default:
                break;
        }
        std::cout << std::endl;
    }
}

void CombatEngine::spawnShade() {
    // Spawn when boss HP crosses 100 or 50 threshold
    if (bossMaxHp >= 150) {
        if (bossHp <= 100 && bossHp > 80) {
            int totalShades = static_cast<int>(shades.size());
            if (totalShades < 1) {
                MoonReplicaShade shade;
                shades.push_back(shade);
                std::cout << "\nA Moon Replica Shade materializes from the Sovereign's aura! (HP: 30)" << std::endl;
            }
        }
        if (bossHp <= 50 && bossHp > 30) {
            int totalShades = static_cast<int>(shades.size());
            if (totalShades < 2) {
                MoonReplicaShade shade;
                shades.push_back(shade);
                std::cout << "\nAnother Moon Replica Shade emerges! (HP: 30)" << std::endl;
            }
        }
    } else {
        // Easy mode: boss max HP is 100, spawn at 50
        if (bossHp <= 50 && bossHp > 30) {
            int totalShades = static_cast<int>(shades.size());
            if (totalShades < 1) {
                MoonReplicaShade shade;
                shades.push_back(shade);
                std::cout << "\nA Moon Replica Shade materializes from the Sovereign's aura! (HP: 30)" << std::endl;
            }
        }
    }
}

void CombatEngine::handleCountdown() {
    if (bossHp <= 30 && !countdownActive) {
        countdownActive = true;
        countdownTurns = 3;
        std::cout << "\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << std::endl;
        std::cout << "  UNZIPPING THE FALSE SKY" << std::endl;
        std::cout << "  The Sovereign begins its ultimate attack!" << std::endl;
        std::cout << "  You have 3 turns to use the Hyperborean Key!" << std::endl;
        std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n" << std::endl;
    } else if (countdownActive) {
        countdownTurns--;
        if (countdownTurns <= 0) {
            std::cout << "\nThe false sky unzips completely..." << std::endl;
            std::cout << "Reality collapses around you." << std::endl;
            combatOver = true;
            playerWon = false;
        } else {
            std::cout << "\n** Countdown: " << countdownTurns << " turns remaining! Use the Hyperborean Key! **" << std::endl;
        }
    }
}

void CombatEngine::handleVictory() {
    std::cout << "\n============================================" << std::endl;
    std::cout << "  VICTORY!" << std::endl;
    std::cout << "============================================\n" << std::endl;
    std::cout << "The Trilune Sovereign staggers, its three moons flickering." << std::endl;
    std::cout << std::endl;
    std::cout << "The Wanderer appears in a burst of anemo: \"Now! While it's weakened!\"" << std::endl;
    std::cout << "He channels a vortex that pins the Sovereign in place." << std::endl;
    std::cout << std::endl;
    std::cout << "Columbina steps forward, her song reaching a crescendo." << std::endl;
    std::cout << "\"This is my purpose... my final lullaby.\"" << std::endl;
    std::cout << "She sacrifices her power to seal the Sovereign permanently." << std::endl;
    std::cout << std::endl;
    std::cout << "The false sky mends. Snezhnaya is saved." << std::endl;
    std::cout << "The three moons fade into ordinary starlight." << std::endl;
    std::cout << std::endl;
    std::cout << "You have completed the Welkin Moon Adventure." << std::endl;
    std::cout << "============================================\n" << std::endl;
    combatOver = true;
    playerWon = true;
}

void CombatEngine::handleDefeat() {
    std::cout << "\n============================================" << std::endl;
    std::cout << "  DEFEAT" << std::endl;
    std::cout << "============================================\n" << std::endl;
    std::cout << "The Trilune Sovereign's power overwhelms you." << std::endl;
    std::cout << "Darkness closes in...\n" << std::endl;

    if (difficulty == Difficulty::HARD) {
        std::cout << "Your reckless approach has consequences." << std::endl;
        std::cout << "Without proper preparation, there was never any hope." << std::endl;
        std::cout << "Game Over." << std::endl;
        return;
    }

    // EASY or MEDIUM: offer retry
    std::cout << "Try again? (y/n): ";
    std::string response;
    std::getline(std::cin, response);
    response = StringUtils::toLower(response);

    if (response == "y" || response == "yes") {
        // Reset all combat state
        Player* player = Player::instance();
        player->setHp(player->getMaxHp());
        player->setDefending(false);
        startCombat(); // restart
    } else {
        std::cout << "Game Over." << std::endl;
    }
}

bool CombatEngine::checkProhibition(const std::string& action) {
    std::string lowerAction = StringUtils::toLower(action);

    switch (currentProhibition) {
        case Prohibition::IRIDESCENT_MOON:
            return lowerAction == "attack";
        case Prohibition::FROST_MOON:
            return lowerAction == "use";
        case Prohibition::ETERNAL_MOON:
            return lowerAction == "defend";
        case Prohibition::NONE:
            return false;
    }
    return false;
}

void CombatEngine::applyProhibitionPenalty() {
    Player* player = Player::instance();
    int penalty = 0;
    std::string moonName;

    switch (currentProhibition) {
        case Prohibition::IRIDESCENT_MOON:
            penalty = 20;
            moonName = "Iridescent Moon";
            break;
        case Prohibition::FROST_MOON:
            penalty = 15;
            moonName = "Frost Moon";
            break;
        case Prohibition::ETERNAL_MOON:
            penalty = 10;
            moonName = "Eternal Moon";
            break;
        case Prohibition::NONE:
            return;
    }

    player->setHp(player->getHp() - penalty);
    if (player->getHp() < 0) player->setHp(0);
    std::cout << "The " << moonName << " punishes your defiance! " << penalty << " damage!" << std::endl;

    if (!player->isAlive()) {
        std::cout << "The prohibition's wrath is too much to bear..." << std::endl;
        combatOver = true;
        playerWon = false;
    }
}
