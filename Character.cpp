//
// Created by Richard Skarbez on 5/7/23.
//

#include "Character.h"
#include "StringUtils.h"

using StringUtils::toLower;

Character::Character(const std::string &n, const std::string &d) : GameObject(n, d) {}

void Character::addItem(Item* item) {
    inventory.push_back(item);
}

void Character::removeItem(const std::string& name) {
    std::string lowerName = toLower(name);
    inventory.erase(
        std::remove_if(inventory.begin(), inventory.end(),
            [&lowerName](Item* item) {
                return toLower(item->getName()) == lowerName;
            }),
        inventory.end()
    );
}

Item* Character::getItem(const std::string& name) {
    std::string lowerName = toLower(name);
    for (auto* item : inventory) {
        if (toLower(item->getName()) == lowerName) {
            return item;
        }
    }
    return nullptr;
}

Item* Character::retrieveItem(const std::string& name) {
    std::string lowerName = toLower(name);
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if (toLower((*it)->getName()) == lowerName) {
            Item* item = *it;
            inventory.erase(it);
            return item;
        }
    }
    return nullptr;
}

std::vector<Item*> Character::getInventory() const {
    return inventory;
}
