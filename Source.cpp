#include <iostream>
#include <string>
using namespace std;

class Actor;
class Scene;
class Item;

class Item
{
    string name;

public:
    Item(string name = "") : name(name) {}

    string GetName() const
    {
        return name;
    }
};

class Actor
{
protected:
    string name;
    string type;

public:
    Actor(string type = "Actor", string name = "Actor")
        : type(type), name(name) {
    }

    string getType() const
    {
        return type;
    }

    string getName() const
    {
        return name;
    }
};

class ActorComponent
{
    Actor* owner;

public:
    ActorComponent(Actor* actor) : owner(actor) {}

    Actor* getOwner() const
    {
        return owner;
    }
};

class Slot
{
    Item* item;

public:
    Slot() : item(nullptr) {}

    void SetItem(const Item& newItem)
    {
        if (item != nullptr)
            delete item;

        item = new Item(newItem);
    }

    void Clear()
    {
        if (item != nullptr)
        {
            delete item;
            item = nullptr;
        }
    }

    bool IsEmpty() const
    {
        return item == nullptr;
    }

    Item* GetItem() const
    {
        return item;
    }

    ~Slot()
    {
        Clear();
    }
};

class Inventory
{
    int slot_num;
    Slot* slots;

public:
    Inventory(int slot_num)
    {
        this->slot_num = slot_num;
        slots = new Slot[slot_num];
    }

    ~Inventory()
    {
        delete[] slots;
    }

    void AddItem(int slotNumber, const Item& item)
    {
        int index = slotNumber - 1;

        if (index >= 0 && index < slot_num)
        {
            if (slots[index].IsEmpty())
                slots[index].SetItem(item);
            else
                cout << "Slot already occupied\n";
        }
    }

    void RemoveItem(int slotNumber)
    {
        int index = slotNumber - 1;

        if (index >= 0 && index < slot_num)
        {
            slots[index].Clear();
        }
    }

    void Print() const
    {
        for (int i = 0; i < slot_num; i++)
        {
            cout << "Slot " << i + 1 << " - ";

            if (slots[i].IsEmpty())
                cout << "Empty\n";
            else
                cout << slots[i].GetItem()->GetName() << "\n";
        }
    }
};

class Scene;

class Character : public Actor
{
    Inventory inventory;
    Scene* scene;

public:
    Character(string name, Scene* scene)
        : Actor("Character", name), inventory(20), scene(scene) {
    }

    Inventory& getInventory()
    {
        return inventory;
    }

    void showInventory()
    {
        inventory.Print();
    }
};

class DroppedItem : public Actor
{
public:
    Item* item;
    int quantity;

    DroppedItem(Item* item, int quantity)
        : Actor("DroppedItem", "DroppedItem"),
        item(item), quantity(quantity) {
    }
};

class Scene
{
    Actor** actors;
    int count;
    int SIZE;

public:
    Scene()
    {
        SIZE = 100;
        count = 0;
        actors = new Actor * [SIZE];
    }

    ~Scene()
    {
        delete[] actors;
    }

    void AddActor(Actor* actor)
    {
        if (count < SIZE)
        {
            actors[count++] = actor;
        }
    }

    void RemoveActor(int index)
    {
        if (index >= 0 && index < count)
        {
            actors[index] = actors[count - 1];
            count--;
        }
    }
};

int main()
{
    Scene scene;

    Character character("Hero", &scene);

    Item sword("Sword");
    Item bag("Bag");
    Item arrows("Arrows");
    Item axe("Axe");

    scene.AddActor(&character);

    character.getInventory().AddItem(1, sword);
    character.getInventory().AddItem(2, bag);
    character.getInventory().AddItem(3, arrows);
    character.getInventory().AddItem(4, axe);

    cout << "Inventory after adding items\n";
    character.showInventory();

    DroppedItem droppedSword(&sword, 1);

    cout << "\nDropped item info:\n";
    cout << droppedSword.getType() << " - "
        << droppedSword.item->GetName()
        << " (Quantity: " << droppedSword.quantity << ")\n";

    cout << "\nRemove item from slot 2\n";
    character.getInventory().RemoveItem(2);

    cout << "\nInventory after removing\n";
    character.showInventory();

    scene.AddActor(&droppedSword);

    cout << "\nActors on scene:\n";
    cout << character.getType() << " - " << character.getName() << endl;
    cout << droppedSword.getType() << " - "
        << droppedSword.item->GetName() << endl;

    return 0;
}

//my class
//class Item { string name; } 
//class Slot { Item* item; } 
//class Inventory { int slot_num; Slot* slots; } 
//class Actor {} 
//class Character : Actor { Inventory inventory; } 
//class DroppedItem : Actor { Item* item; int quantity; } 
//class Scene { Actor** actors; AddActor(Actor* actor); RemoveActor(int index); } 