//
// Created by Richard Skarbez on 5/7/23.
//

#include "Player.h"

Player *Player::playerInstance = nullptr;

void Player::setCurrentRoom(Room* room) {
    currentRoom = room;
}

Room* Player::getCurrentRoom() const {
    return currentRoom;
}

int Player::getHp() const {
    return hp;
}

int Player::getMaxHp() const {
    return maxHp;
}

void Player::setHp(int newHp) {
    hp = newHp;
}

void Player::takeDamage(int damage) {
    if (defending) {
        damage /= 2;
        defending = false;
    }
    hp -= damage;
    if (hp < 0) {
        hp = 0;
    }
}

void Player::heal(int amount) {
    hp += amount;
    if (hp > maxHp) {
        hp = maxHp;
    }
}

bool Player::isAlive() const {
    return hp > 0;
}

bool Player::isDefending() const {
    return defending;
}

void Player::setDefending(bool def) {
    defending = def;
}
