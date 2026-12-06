// Zadatak 4: u programu je sest gresaka.
// Tri javlja kompajler, a tri se vide tek kad se program pokrene.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
    std::string name;
public:
    Enemy(const std::string& n) : name(n) {}
    //~Enemy() {} destruktor nije virtualan pa se poziva samo ~Enemy ne i ~Goblin i ~Bat
    virtual ~Enemy() {}
    virtual void update() = 0;
    const std::string& get_name() const { return name; }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}
    ~Goblin() { std::cout << "~Goblin\n"; }
    void update() override { std::cout << "Goblin trci\n"; }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}
    ~Bat() { std::cout << "~Bat\n"; }
    //void fly() { std::cout << "Bat leti\n"; } Bat nije implementirao virtualnu update() pa je ostao apstraktan i make_unique<Bat>() se ne moze prevesti
    void update() override { std::cout << "Bat leti\n"; }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin") return std::make_unique<Goblin>();
    if (type == "bat") return std::make_unique<Bat>();
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
    //std::vector<std::unique_ptr<Enemy>> enemies = { spawn("goblin"), spawn("bat") };  vektor se puni s push_back

    std::vector<std::unique_ptr<Enemy>> enemies;
    enemies.push_back(spawn("goblin"));
    enemies.push_back(spawn("bat"));
    //enemies.push_back(std::move(boss)); premjestanje ne smije biti prije ispisa

    auto boss = spawn("goblin");
    //std::unique_ptr<Enemy> target = boss; unique_ptr moze imati samo jednog vlasnika pa je ovakvo kopiranje zabranjeno
    Enemy* target = boss.get();
    std::cout << "boss: " << boss->get_name() << '\n';
    enemies.push_back(std::move(boss));

    for (const auto& e : enemies)
        e->update();
    std::cout << "meta: " << target->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }
    //zamijenjen redosljed catch-eva
    catch (const std::invalid_argument& e) {
        std::cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "nesto nije u redu\n";
    }

}

/* Ocekivani ispis nakon ispravljanja:
boss: Goblin
Goblin trci
Bat leti
Goblin trci
meta: Goblin
nepoznat tip: nepoznat neprijatelj: dragon
~Goblin
~Bat
~Goblin
*/
