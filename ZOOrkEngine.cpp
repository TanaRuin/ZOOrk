//
// Created by Richard Skarbez on 5/7/23.
//

#include "ZOOrkEngine.h"
#include "NPC.h"
#include "StringUtils.h"

ZOOrkEngine::ZOOrkEngine(std::shared_ptr<Room> start) {
    player = Player::instance();
    player->setCurrentRoom(start.get());

    showDashboard();

    player->getCurrentRoom()->enter();
}

void ZOOrkEngine::showDashboard() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║                                                          ║\n";
    std::cout << "  ║     ☾ SONG OF THE WELKIN MOON ☽                          ║\n";
    std::cout << "  ║                                                          ║\n";
    std::cout << "  ║         A ZOOrk Adventure in Nod-Krai                    ║\n";
    std::cout << "  ║                                                          ║\n";
    std::cout << "  ║    Inspired by Genshin Impact's Lunar Prophecy           ║\n";
    std::cout << "  ║                                                          ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
    std::cout << "  The Trilune's balance is shattered. Dark forces stir in\n";
    std::cout << "  the frozen reaches of Nod-Krai, and the Wild Hunt rides\n";
    std::cout << "  once more beneath a bleeding moon.\n";
    std::cout << "\n";
    std::cout << "  You are the Traveler, arrived from Natlan to uncover the\n";
    std::cout << "  truth behind the Hyperborean moon cycle's corruption.\n";
    std::cout << "\n";
    std::cout << "  ──────────────────────────────────────────────────────────\n";
    std::cout << "    1. Start Adventure\n";
    std::cout << "    2. Help / Commands\n";
    std::cout << "    3. Quit\n";
    std::cout << "  ──────────────────────────────────────────────────────────\n";
    std::cout << "\n";

    bool menuActive = true;
    while (menuActive) {
        std::cout << "  Select> ";
        std::string input;
        std::getline(std::cin, input);

        if (input == "1") {
            std::cout << "\n  The journey begins...\n\n";
            menuActive = false;
        } else if (input == "2") {
            std::cout << "\n";
            std::cout << "  ╔══════════════════════════════════════════════════════════╗\n";
            std::cout << "  ║  COMMANDS:                                               ║\n";
            std::cout << "  ║    go <direction>  - Move (north/south/east/west/up/down)║\n";
            std::cout << "  ║    look            - Examine your surroundings           ║\n";
            std::cout << "  ║    look <item>     - Examine a specific item             ║\n";
            std::cout << "  ║    talk            - See who you can talk to             ║\n";
            std::cout << "  ║    talk <npc>      - Talk to an NPC                      ║\n";
            std::cout << "  ║    take <item>     - Pick up an item                     ║\n";
            std::cout << "  ║    drop <item>     - Drop an item from inventory         ║\n";
            std::cout << "  ║    inventory / i   - View your inventory                 ║\n";
            std::cout << "  ║    quit            - End the game                        ║\n";
            std::cout << "  ╚══════════════════════════════════════════════════════════╝\n";
            std::cout << "\n";
        } else if (input == "3") {
            std::cout << "  Farewell, Traveler. May the moon guide your path.\n";
            gameOver = true;
            return;
        } else {
            std::cout << "  Please enter 1, 2, or 3.\n";
        }
    }
}

void ZOOrkEngine::run() {
    while (!gameOver) {
        std::cout << "> ";

        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) continue;

        std::vector<std::string> words = tokenizeString(input);
        std::string command = words[0];
        std::vector<std::string> arguments(words.begin() + 1, words.end());

        if (command == "go" || command == "north" || command == "south" ||
            command == "east" || command == "west" || command == "up" ||
            command == "down" || command == "n" || command == "s" ||
            command == "e" || command == "w" || command == "u" || command == "d") {
            if (command != "go") {
                arguments.insert(arguments.begin(), command);
            }
            handleGoCommand(arguments);
        } else if ((command == "look") || (command == "inspect") || (command == "examine")) {
            handleLookCommand(arguments);
        } else if ((command == "take") || (command == "get") || (command == "grab")) {
            handleTakeCommand(arguments);
        } else if (command == "drop") {
            handleDropCommand(arguments);
        } else if (command == "talk") {
            handleTalkCommand(arguments);
        } else if (command == "inventory" || command == "i") {
            handleInventoryCommand(arguments);
        } else if (command == "quit" || command == "exit") {
            handleQuitCommand(arguments);
        } else {
            std::cout << "I don't understand that command.\n";
        }
    }
}

void ZOOrkEngine::handleGoCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Go where? Please specify a direction (north, south, east, west, up, down).\n";
        return;
    }

    std::string direction;
    if (arguments[0] == "n" || arguments[0] == "north") {
        direction = "north";
    } else if (arguments[0] == "s" || arguments[0] == "south") {
        direction = "south";
    } else if (arguments[0] == "e" || arguments[0] == "east") {
        direction = "east";
    } else if (arguments[0] == "w" || arguments[0] == "west") {
        direction = "west";
    } else if (arguments[0] == "u" || arguments[0] == "up") {
        direction = "up";
    } else if (arguments[0] == "d" || arguments[0] == "down") {
        direction = "down";
    } else {
        direction = arguments[0];
    }

    Room* currentRoom = player->getCurrentRoom();
    auto passage = currentRoom->getPassage(direction);
    player->setCurrentRoom(passage->getTo());
    passage->enter();
}

void ZOOrkEngine::handleLookCommand(std::vector<std::string> arguments) {
    Room* currentRoom = player->getCurrentRoom();

    if (arguments.empty()) {
        // Look at the room
        std::cout << "\n--- " << currentRoom->getName() << " ---\n";
        std::cout << currentRoom->getDescription() << "\n";

        // Show items in the room
        std::vector<Item*> roomItems = currentRoom->getItems();
        if (!roomItems.empty()) {
            std::cout << "You can see:\n";
            for (auto* item : roomItems) {
                std::cout << "  - " << item->getName() << "\n";
            }
        }

        // Show NPCs in the room
        std::vector<NPC*> roomNPCs = currentRoom->getNPCs();
        if (!roomNPCs.empty()) {
            for (auto* npc : roomNPCs) {
                std::cout << npc->getName() << " is here.\n";
            }
        }

        // Show exits
        auto passages = currentRoom->getPassageMap();
        if (!passages.empty()) {
            std::cout << "Exits:";
            for (auto& [dir, passage] : passages) {
                std::cout << " " << dir;
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    } else {
        // Look at a specific item
        std::string itemName = StringUtils::joinWords(arguments);

        // Search in room first
        Item* item = currentRoom->getItem(itemName);
        if (item) {
            std::cout << item->getName() << ": " << item->getDescription() << "\n";
            return;
        }

        // Search in player inventory
        item = player->getItem(itemName);
        if (item) {
            std::cout << item->getName() << ": " << item->getDescription() << "\n";
            return;
        }

        std::cout << "You don't see \"" << itemName << "\" here.\n";
    }
}

void ZOOrkEngine::handleTakeCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Take what? Please specify an item.\n";
        return;
    }

    std::string itemName = StringUtils::joinWords(arguments);

    Room* currentRoom = player->getCurrentRoom();
    Item* item = currentRoom->getItem(itemName);

    if (item) {
        Item* retrieved = currentRoom->retrieveItem(itemName);
        player->addItem(retrieved);
        std::cout << "Taken: " << retrieved->getName() << "\n";
    } else {
        std::cout << "There is no \"" << itemName << "\" here to take.\n";
    }
}

void ZOOrkEngine::handleDropCommand(std::vector<std::string> arguments) {
    if (arguments.empty()) {
        std::cout << "Drop what? Please specify an item.\n";
        return;
    }

    std::string itemName = StringUtils::joinWords(arguments);

    Item* item = player->getItem(itemName);

    if (item) {
        Item* retrieved = player->retrieveItem(itemName);
        Room* currentRoom = player->getCurrentRoom();
        currentRoom->addItem(retrieved);
        std::cout << "Dropped: " << retrieved->getName() << "\n";
    } else {
        std::cout << "You're not carrying \"" << itemName << "\".\n";
    }
}

void ZOOrkEngine::handleInventoryCommand(std::vector<std::string> arguments) {
    std::vector<Item*> inv = player->getInventory();

    if (inv.empty()) {
        std::cout << "You are not carrying anything.\n";
    } else {
        std::cout << "You are carrying:\n";
        for (auto* item : inv) {
            std::cout << "  - " << item->getName() << "\n";
        }
    }
}

void ZOOrkEngine::handleTalkCommand(std::vector<std::string> arguments) {
    Room* currentRoom = player->getCurrentRoom();
    std::vector<NPC*> roomNPCs = currentRoom->getNPCs();

    if (roomNPCs.empty()) {
        std::cout << "There is no one to talk to here.\n";
        return;
    }

    if (arguments.empty()) {
        // List NPCs in the room
        std::cout << "You can talk to:";
        for (size_t i = 0; i < roomNPCs.size(); ++i) {
            if (i > 0) std::cout << ",";
            std::cout << " " << roomNPCs[i]->getName();
        }
        std::cout << "\n";
        return;
    }

    // Join arguments to form NPC name
    std::string npcName = StringUtils::joinWords(arguments);

    NPC* npc = currentRoom->getNPC(npcName);
    if (npc) {
        std::string dialogue = npc->getNextDialogue();
        std::cout << npc->getName() << ": " << dialogue << "\n";
    } else {
        std::cout << "There is no one named " << npcName << " here.\n";
    }
}

void ZOOrkEngine::handleQuitCommand(std::vector<std::string> arguments) {
    std::string input;
    std::cout << "Are you sure you want to QUIT? (y/n)\n> ";
    std::getline(std::cin, input);
    std::string quitStr = makeLowercase(input);

    if (quitStr == "y" || quitStr == "yes") {
        gameOver = true;
        std::cout << "Farewell, Traveler. May the Welkin Moon watch over you.\n";
    }
}

std::vector<std::string> ZOOrkEngine::tokenizeString(const std::string &input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ' ')) {
        if (!token.empty()) {
            tokens.push_back(makeLowercase(token));
        }
    }

    return tokens;
}

std::string ZOOrkEngine::makeLowercase(std::string input) {
    return StringUtils::toLower(input);
}
