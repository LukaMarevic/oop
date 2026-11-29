// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Item
{
    std::string title;
public:
    Item(const std::string& title) : title(title) {}
    virtual ~Item() {}

    virtual void print() const
    {
        std::cout << title;
    }
};

class Book : public Item
{
    std::string autor;
public:
    Book(const std::string& title, const std::string& autor)
        : Item(title), autor(autor) {}

    void print() const override
    {
        Item::print();
        std::cout << " (" << autor << ")";
    }
};

class Film : public Item
{
    int minute;
public:
    Film(const std::string& title, int minute)
        : Item(title), minute(minute) {}

    void print() const override
    {
        Item::print();
        std::cout << " [" << minute << " min]";
    }
};

class Member
{
    std::string ime;
    std::vector<Item*> items;
public:
    Member(const std::string& ime) : ime(ime) {}

    void add(Item* item)
    {
        items.push_back(item);
    }

    Item* remove(int index)
    {
        if (index < 0 || index >= static_cast<int>(items.size()))
        {
            return nullptr;
        }
        Item* item = items[index];
        items.erase(items.begin() + index);
        return item;
    }

    void print() const
    {
        std::cout << ime << ":";
        for (const Item* i : items)
        {
            std::cout << " ";
            i->print();
        }
        std::cout << "\n";
    }
};

class Library
{
    std::vector<Item*> items;
public:
    void add(Item* item)
    {
        items.push_back(item);
    }

    bool lend(int index, Member& member)
    {
        if (index < 0 || index >= static_cast<int>(items.size()))
        {
            return false;
        }
        member.add(items[index]);
        items.erase(items.begin() + index);
        return true;
    }

    bool take_back(Member& member, int index)
    {
        Item* item = member.remove(index);
        if (item == nullptr)
        {
            return false;
        }
        items.push_back(item);
        return true;
    }

    void print() const
    {
        std::cout << "knjiznica:";
        for (const Item* i : items)
        {
            std::cout << ' ';
            i->print();
        }
        std::cout << "\n";
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/
