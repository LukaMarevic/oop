// Vjezba 8, zadatak 5: napisite klase Account, SavingsAccount i CurrentAccount iznad funkcija.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Account
{
    std::string ime;
    double stanje;

protected:
    void change(double amount)
    {
        stanje += amount;
    }

public:
    Account(const std::string& ime, double stanje)
        : ime(ime), stanje(stanje) {}

    virtual ~Account() {}

    double balance() const
    {
        return stanje;
    }

    virtual bool withdraw(double amount)
    {
        if (stanje - amount < 0)
        {
            return false;
        }
        change(-amount);
        return true;
    }

    virtual void month_end() {}

    void print() const
    {
        std::cout << ime << ": " << stanje << "\n";
    }
};

class SavingsAccount : public Account
{
    double rate;
public:
    SavingsAccount(const std::string& ime, double stanje, double rate)
        : Account(ime, stanje), rate(rate) {}

    void month_end() override
    {
        change(balance() * rate);
    }
};

class CurrentAccount : public Account
{
    double granica;

public:
    CurrentAccount(const std::string& ime, double stanje, double granica)
        : Account(ime, stanje), granica(granica) {}
    bool withdraw(double amount) override
    {
        if (balance() - amount < -granica)
        {
            return false;
        }
        change(-amount);
        return true;
    }
};

void end_by_value(Account a) { a.month_end(); }
void end_by_ref(Account& a) { a.month_end(); }

int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);
    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = {&ana, &marko};

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';
    std::cout << '\n';
    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/
