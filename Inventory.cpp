#include "Inventory.hpp"
// Ramzy Elshabasy

// The Constructor
Inventory::Inventory(const std::vector<std::vector<Item>> &items, Item *equipped) : inventory_grid_(items), equipped_(equipped), weight_(0.0), item_count_(0) {
    for (int row = 0; row < inventory_grid_.size(); row++) { // We use a nested loop to traverse through a 2D vector.
        for (int col = 0; col < inventory_grid_[row].size(); col++) {
            if (inventory_grid_[row][col].type_ != ItemType::NONE) { // If an item is found then update the weight_ and the item_count_.
                Item item = inventory_grid_[row][col];
                weight_ += item.weight_;
                item_count_++;
            }
        }
    }
}

// Mutator Methods

void Inventory::equip(Item *itemToEquip) {
    equipped_ = itemToEquip;
}

void Inventory::discardEquipped() {
    if (equipped_ != nullptr) { // Deletes the equipped_ item and sets it to nullptr if it isn't empty.
        delete equipped_;
        equipped_ = nullptr;
    }
}

// Accessors Methods

Item *Inventory::getEquipped() const {

    return equipped_;
}

std::vector<std::vector<Item>> Inventory::getItems() const {
    return inventory_grid_;
}

float Inventory::getWeight() const {
    return weight_;
}

size_t Inventory::getCount() const {
    return item_count_;
}

Item Inventory::at(const size_t &row, const size_t &col) const {
    if ((row >= inventory_grid_.size()) || (col >= inventory_grid_[row].size())) { // If the function is out of bounds, then throw an error.
        throw std::out_of_range("Index out of the range.");
    }

    return inventory_grid_[row][col]; // If in bounds, return the item.
}

bool Inventory::store(const size_t &row, const size_t &col, const Item &pickup) {
    if ((row >= inventory_grid_.size()) || (col >= inventory_grid_[row].size())) {
        throw std::out_of_range("Index out of the range."); // If the function is out of bounds, then throw an error.
    }

    if (inventory_grid_[row][col].type_ != ItemType::NONE) { // If slot is already occupied then return false.
        return false;
    }

    inventory_grid_[row][col] = pickup; // If the slot isn't occupied, update everything accordingly and return true.
    weight_ += pickup.weight_;
    item_count_++;

    return true;
}

// The Big 5 Methods

Inventory::Inventory(const Inventory &rhs) : inventory_grid_(rhs.inventory_grid_), weight_(rhs.weight_), item_count_(rhs.item_count_) {
    if (rhs.equipped_) { // We make a deep copy to the Inventory object rhs and set all our variables to it.
        equipped_ = new Item(*rhs.equipped_);
    } else {
        equipped_ = nullptr;
    }
}

Inventory::Inventory(Inventory &&rhs) : inventory_grid_(std::move(rhs.inventory_grid_)), equipped_(rhs.equipped_), weight_(rhs.weight_), item_count_(rhs.item_count_) {
    rhs.equipped_ = nullptr; // We move the ownership of the varibles r-values to object rhs.
    rhs.item_count_ = 0;     // we make it in a valid but empty state by setting everything to default values.
    rhs.weight_ = 0.0;
}

Inventory &Inventory::operator=(const Inventory &rhs) {

    if (this == &rhs) { // If the parameter passed matches the object rhs then we return it.
        return *this;
    }

    delete equipped_; // Otherwise we make a deep copy to the rhs object and return the parameter.
    equipped_ = rhs.equipped_ ? new Item(*rhs.equipped_) : nullptr;

    inventory_grid_ = rhs.inventory_grid_;
    weight_ = rhs.weight_;
    item_count_ = rhs.item_count_;

    return *this;
}

Inventory &Inventory::operator=(Inventory &&rhs) {
    if (this == &rhs) { // If the parameter passed matches the object rhs then we return it.
        return *this;
    }

    delete equipped_; // Otherwise we move the ownership of the varibles r-values to object rhs and make it in a valid but empty state.
    equipped_ = rhs.equipped_;
    rhs.equipped_ = nullptr;

    item_count_ = rhs.item_count_;
    rhs.item_count_ = 0;

    weight_ = rhs.weight_;
    rhs.weight_ = 0.0;

    inventory_grid_ = std::move(rhs.inventory_grid_);

    return *this;
}

// Destructor Method

Inventory::~Inventory() { // Removes all memory allocated items.
    delete equipped_;
    equipped_ = nullptr;
}
