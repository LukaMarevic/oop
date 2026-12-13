// Program za testiranje: zadatak 3
// Strukturu Patient i klasu Clinic napisite iznad funkcije print.
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>

struct Patient {
    std::string name;
    int urgency;
};

bool operator<(const Patient& a, const Patient& b) {
    return a.urgency < b.urgency;
}

class Clinic {
    std::queue<Patient> regular_;
    std::priority_queue<Patient> urgent_;

public:
    void arrive(const std::string& name) {
        regular_.push(Patient{name, 0});
    }

    void arrive_urgent(const std::string& name, int urgency) {
        urgent_.push(Patient{name, urgency});
    }

    Patient next() {
        if (!urgent_.empty()) {
            Patient p = urgent_.top();
            urgent_.pop();
            return p;
        }
        if (!regular_.empty()) {
            Patient p = regular_.front();
            regular_.pop();
            return p;
        }
        throw std::logic_error("nitko ne ceka");
    }

    int waiting() const {
        return static_cast<int>(regular_.size() + urgent_.size());
    }
};

void print(const Patient& p) {
    std::cout << "pregled: " << p.name << " (" << p.urgency << ")\n";
}

int main() {
    Clinic clinic;
    clinic.arrive("Ana");
    clinic.arrive("Marko");
    clinic.arrive_urgent("Ivo", 3);                     // ime, hitnost
    clinic.arrive("Petra");
    clinic.arrive_urgent("Lucija", 5);
    std::cout << "ceka: " << clinic.waiting() << '\n';

    print(clinic.next());
    print(clinic.next());
    clinic.arrive_urgent("Tomislav", 4);
    while (clinic.waiting() > 0)
        print(clinic.next());

    try {
        clinic.next();
    } catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
ceka: 5
pregled: Lucija (5)
pregled: Ivo (3)
pregled: Tomislav (4)
pregled: Ana (0)
pregled: Marko (0)
pregled: Petra (0)
greska: nitko ne ceka
*/
