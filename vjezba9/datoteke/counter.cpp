#include <iostream>
#include "counter.h"
#include "animal.h"

void Counter::add(const Animal& animal) {
    std::cout << "dodan: " << animal.species() << '\n';
    total += animal.legs();
}
