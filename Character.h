//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_CHARACTER_H
#define ZOORK_CHARACTER_H

#include "GameObject.h"
#include "Item.h"
#include <vector>

class Character : public GameObject {
public:
    Character(const std::string &, const std::string &);

    void addItem(Item* item);
    void removeItem(const std::string& name);
    Item* getItem(const std::string& name);
    Item* retrieveItem(const std::string& name);
    std::vector<Item*> getInventory() const;

protected:
    std::vector<Item*> inventory;
};

#endif //ZOORK_CHARACTER_H
