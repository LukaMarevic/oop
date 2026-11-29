// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Vehicle
{
    std::string ime;
    double km;
    double potrosnja;
public:
    Vehicle(const std::string& ime, double km, double potrosnja)
        : ime(ime), km(km), potrosnja(potrosnja) {}

    virtual ~Vehicle() {}

    virtual double consumption() const
    {
        return potrosnja;
    }

    double fuel() const
    {
        return km * consumption() / 100;
    }

    virtual void print() const
    {
        std::cout << ime << ": " << fuel() << " l";
    }
};

class Car : public Vehicle
{
    bool eco;
public:
    Car(const std::string& ime, double km, double potrosnja, bool eco)
        : Vehicle(ime, km, potrosnja), eco(eco) {}

    double consumption() const override
    {
        if (eco)
        {
            return 0.8 * Vehicle::consumption();
        }
        return Vehicle::consumption();
    }
};

class Truck : public Vehicle
{
    int teret;
public:
    Truck(const std::string& ime, double km, double potrosnja, int teret)
        : Vehicle(ime, km, potrosnja), teret(teret) {}

    double consumption() const override
    {
        return Vehicle::consumption() + 2 * teret;
    }

    void print() const override
    {
        Vehicle::print();
        std::cout << " (teret " << teret << " t)";
    }
};

int main()
{
    // Car: ime, kilometri, osnovna potrosnja (l/100 km), eco nacin
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    // Truck: ime, kilometri, osnovna potrosnja (l/100 km), teret u tonama
    Truck iveco("Iveco", 300, 20.0, 5);

    std::vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet) {
        v->print();
        std::cout << '\n';
        total += v->fuel();
    }
    std::cout << "ukupno: " << total << " l\n";
    return 0;
}

/*
Ocekivani ispis:

    Clio: 12 l
    Yaris: 9.6 l
    Iveco: 90 l (teret 5 t)
    ukupno: 111.6 l
*/
