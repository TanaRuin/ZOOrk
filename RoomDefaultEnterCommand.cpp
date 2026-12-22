//
// Created by Richard Skarbez on 5/7/23.
//

#include "RoomDefaultEnterCommand.h"
#include "Room.h"
#include "NPC.h"

void RoomDefaultEnterCommand::execute() {
    Room* room = static_cast<Room*>(gameObject);

    std::cout << "\n--- " << room->getName() << " ---\n";
    std::cout << room->getDescription() << "\n";

    // Show items in the room
    std::vector<Item*> items = room->getItems();
    if (!items.empty()) {
        std::cout << "You can see:\n";
        for (auto* item : items) {
            std::cout << "  - " << item->getName() << "\n";
        }
    }

    // Show NPCs in the room
    std::vector<NPC*> npcs = room->getNPCs();
    if (!npcs.empty()) {
        for (auto* npc : npcs) {
            std::cout << npc->getName() << " is here.\n";
        }
    }

    // Show exits
    auto passages = room->getPassageMap();
    if (!passages.empty()) {
        std::cout << "Exits:";
        for (auto& [dir, passage] : passages) {
            std::cout << " " << dir;
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}
