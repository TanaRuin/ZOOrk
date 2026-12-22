//
// Created by Richard Skarbez on 5/7/23.
//

#ifndef ZOORK_ROOM_H
#define ZOORK_ROOM_H

#include "Character.h"
#include "RoomDefaultEnterCommand.h"
#include "Item.h"
#include "NPC.h"
#include "Location.h"
#include <map>
#include <vector>

class Passage;

class Room : public Location {
public:
    Room(const std::string &, const std::string &);

    Room(const std::string &, const std::string &, std::shared_ptr<Command>);

    void addItem(Item* item);
    void removeItem(const std::string& name);
    Item* getItem(const std::string& name);
    Item* retrieveItem(const std::string& name);
    std::vector<Item*> getItems() const;

    void addNPC(NPC* npc);
    NPC* getNPC(const std::string& name);
    std::vector<NPC*> getNPCs() const;

    void addPassage(const std::string &, std::shared_ptr<Passage>);

    void removePassage(const std::string &);

    std::shared_ptr<Passage> getPassage(const std::string &);

    std::map<std::string, std::shared_ptr<Passage>> getPassageMap() const;

protected:
    std::vector<Item*> items;
    std::vector<NPC*> npcs;
    std::map<std::string, std::shared_ptr<Passage>> passageMap;
};


#endif //ZOORK_ROOM_H
