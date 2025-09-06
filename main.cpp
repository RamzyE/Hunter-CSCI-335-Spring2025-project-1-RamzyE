#include "Guild.hpp"
#include "Inventory.hpp"
#include "Item.hpp"
#include "Player.hpp"

int main() {
    Guild sunBros;

    Item *Item1 = new Item();
    Item1->name_ = "Sword";
    Item1->weight_ = 5.5;
    Item1->type_ = ItemType::WEAPON;

    Item *Item2 = new Item();
    Item2->name_ = "Bow";
    Item2->weight_ = 2.0;
    Item2->type_ = ItemType::WEAPON;

    Inventory sunBroInventory;
    sunBroInventory.equip(Item1);



    Player member1("Player");
    return 0;
}