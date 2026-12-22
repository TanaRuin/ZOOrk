//
// Created by Richard Skarbez on 5/7/23.
//

#include "NullPassage.h"
#include "Room.h"
#include "StringUtils.h"

#include <utility>

using StringUtils::toLower;

Room::Room(const std::string &n, const std::string &d) : Location(n, d) {
    enterCommand = std::make_shared<RoomDefaultEnterCommand>(this);
}

Room::Room(const std::string &n, const std::string &d, std::shared_ptr<Command> c) : Location(n, d, std::move(c)) {}

void Room::addItem(Item* item) {
    items.push_back(item);
}

void Room::removeItem(const std::string& name) {
    std::string lowerName = toLower(name);
    items.erase(
        std::remove_if(items.begin(), items.end(),
            [&lowerName](Item* item) {
                return toLower(item->getName()) == lowerName;
            }),
        items.end()
    );
}

Item* Room::getItem(const std::string& name) {
    std::string lowerName = toLower(name);
    for (auto* item : items) {
        if (toLower(item->getName()) == lowerName) {
            return item;
        }
    }
    return nullptr;
}

Item* Room::retrieveItem(const std::string& name) {
    std::string lowerName = toLower(name);
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (toLower((*it)->getName()) == lowerName) {
            Item* item = *it;
            items.erase(it);
            return item;
        }
    }
    return nullptr;
}

std::vector<Item*> Room::getItems() const {
    return items;
}

void Room::addNPC(NPC* npc) {
    npcs.push_back(npc);
}

NPC* Room::getNPC(const std::string& name) {
    std::string lowerName = toLower(name);
    for (auto* npc : npcs) {
        if (toLower(npc->getName()) == lowerName) {
            return npc;
        }
    }
    return nullptr;
}

std::vector<NPC*> Room::getNPCs() const {
    return npcs;
}

void Room::addPassage(const std::string &direction, std::shared_ptr<Passage> p) {
    passageMap[direction] = std::move(p);
}

void Room::removePassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        passageMap.erase(direction);
    }
}

std::shared_ptr<Passage> Room::getPassage(const std::string &direction) {
    if (passageMap.contains(direction)) {
        return passageMap[direction];
    } else {
        std::cout << "It is impossible to go " << direction << "!\n";
        return std::make_shared<NullPassage>(this);
    }
}

std::map<std::string, std::shared_ptr<Passage>> Room::getPassageMap() const {
    return passageMap;
}
