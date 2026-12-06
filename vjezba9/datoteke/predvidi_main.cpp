// Zadatak 3: prije pokretanja napisite sto ce program ispisati.
#include <iostream>
#include <stdexcept>
#include <string>

class Trace {
    std::string name;
public:
    Trace(const std::string& n) : name(n) { std::cout << "+" << name << ' '; }
    ~Trace() { std::cout << "-" << name << ' '; }
};

void load_enemies() {
    Trace c("c");
    throw std::out_of_range("nema neprijatelja");
    std::cout << "load_enemies kraj ";
}

void load_map() {
    Trace b("b");
    load_enemies();
    std::cout << "load_map kraj ";
}

void load_level() {
    Trace a("a");
    try {
        load_map();
    }
    catch (const std::invalid_argument& e) {
        std::cout << "| load_level: " << e.what() << ' ';
    }
    std::cout << "load_level kraj ";
}

int main() {
    try {
        load_level();
    }
    catch (const std::runtime_error& e) {
        std::cout << "| main logic_error: " << e.what() << ' ';
    }
    catch (const std::exception& e) {
        std::cout << "| main exception: " << e.what() << ' ';
    }
    std::cout << "| kraj\n";
}

/*
+a +b +c -c -b -a | main logic_error: nema neprijatelja | kraj

load_level stvara a, load_map stvara b, load_enemies stvara c. Ispis je +a +b +c
load_enemies baca out_of_range, redak load_enemies kraj se nikad ne izvrsi
Stog se odmotava pa se objekti unistavaju obrnutim redom od nastanka: -c, -b, redak load_map kraj se preskace.
U load_level catch prima samo invalid_argument. out_of_range mu nije podtip, nego "brat" jer oba nasljeduju logic_error
Handler se preskace, a se unistava i iznimka ide u main
U main prvi catch hvata iznimku, out_of_range je izveden logic_error, a catch se provjerava redom i uzima se prvi koji odgovara
Zato drugi catch nikad ne dode na red
Nakon handlera ispisuje se | kraj

+a +b +c -c -b | load_level: nema neprijatelja load_level kraj -a | kraj

+a +b +c -c -b -a | main exception: nema neprijatelja | kraj
*/
