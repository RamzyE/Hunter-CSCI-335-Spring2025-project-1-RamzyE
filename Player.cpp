#include "Player.hpp"
// Ramzy Elshabasy

// The Constructor
Player::Player(const std::string &name, const Inventory &inventory) : inventory_(inventory), name_(name) {
}

// Accessor Methods
std::string Player::getName() const {
    return name_;
}

Inventory &Player::getInventoryRef() {
    return inventory_;
}

// Big 4

Player::Player(const Player &rhs) : inventory_(rhs.inventory_), name_(rhs.name_) {
} // We make a deep copy of the variables to the player object rhs.

Player::Player(Player &&rhs) : inventory_(std::move(rhs.inventory_)), name_(std::move(rhs.name_)) {
} // We transfer the ownership to rhs.

Player &Player::operator=(const Player &rhs) {
    if (this == &rhs) { // If the parameter passed matches the object rhs then we return it.
        return *this;
    }

    name_ = rhs.name_; // Otherwise We make a deep copy of the variables and return the parameter.
    inventory_ = rhs.inventory_;
    return *this;
}

Player &Player::operator=(Player &&rhs) {
    if (this == &rhs) { // If the parameter passed matches the object rhs then we return it.
        return *this;
    }

    name_ = std::move(rhs.name_); // Otherwise we transfer the ownership to rhs and return the parameter.
    inventory_ = std::move(rhs.inventory_);
    return *this;
}