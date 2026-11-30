// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy
{
protected:
    std::string ime;
    int zdravlje;
public:
    Enemy(const std::string& n, int m) : ime(n), zdravlje(m) {}
    virtual ~Enemy() {
        std::cout << ime << " nestaje\n";
    }

    virtual void take_damage(int d)
    {
        zdravlje -= d;

        if (zdravlje < 0)
        {
            zdravlje = 0;
        }
    }

    int get_health() const {
        return zdravlje;
    }

    std::string get_name() const {
        return ime;
    }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin", 20) {}
};

class Bat : public Enemy
{
    int i = 1;
public:
    Bat() : Enemy("Bat", 15) {}

    void take_damage(int d) override {
        if (i % 2 == 0)
        {
            zdravlje -= d;
        }
        else
        {
            std::cout << "Bat izbjegne udarac\n";
        }
        i++;

        if (zdravlje < 0)
        {
            zdravlje = 0;
        }
    }
};

class Ghost : public Enemy
{
public:
    Ghost() : Enemy("Ghost", 30) {}

    void take_damage(int d) override {
        zdravlje -= d / 2;

        if (zdravlje < 0)
        {
            zdravlje = 0;
        }
    }
};

std::unique_ptr<Enemy> spawn(const std::string& type)
{
    if (type == "goblin")
    {
        return std::make_unique<Goblin>();
    }

    else if (type == "bat")
    {
        return std::make_unique<Bat>();
    }

    else if (type == "ghost")
    {
        return std::make_unique<Ghost>();
    }

    else
    {
        std::cout << "neprijatelj nepoznat: " << type << "\n";
        return NULL;
    }
}

class Level
{
    std::vector<std::unique_ptr<Enemy>> neprijatelji;
public:
    Level() {}

    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    void add(std::unique_ptr<Enemy> e)
    {
        neprijatelji.push_back(std::move(e));
    }

    int size()
    {
        return neprijatelji.size();
    }

    void remove_dead()
    {
        for (int i = 0; i < neprijatelji.size();)
        {
            if (neprijatelji[i]->get_health() <= 0)
            {
                neprijatelji.erase(
                    neprijatelji.begin() + i
                );
            }
            else
            {
                i++;
            }
        }
    }

    void explode(int d)
    {
        for (int i = 0; i < neprijatelji.size(); i++) {
            neprijatelji[i]->take_damage(d);
        }
    }

    void print() const
    {
        for (const auto& e : neprijatelji)
        {
            std::cout << e->get_name()
                      << " (" << e->get_health() << ")\n";
        }
    }

};

int main() {
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(std::move(ghost));
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try {
        level.add(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
    }

    // Level copy = level;     // ne smije se prevesti

    std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/
