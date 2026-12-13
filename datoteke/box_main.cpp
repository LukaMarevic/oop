// Program za testiranje: zadatak 1
// Klasu Box<T> napisite iznad strukture Song.
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class Box {
    T value_;
    bool ima;

public:
    Box() : value_(), ima(false) {}
    Box(const T& x) : value_(x), ima(true) {}

    void set(const T& x) { value_ = x; ima = true; }
    void clear() { ima = false; }
    bool is_empty() const { return !ima; }

    const T& get() const {
        if (!ima)
        {
            throw std::logic_error("kutija je prazna");
        }
        return value_;
    }

    T get_or(const T& fallback) const {
        return ima ? value_ : fallback;
    }
};

struct Song {
    std::string title;
    std::string artist;
};

std::ostream& operator<<(std::ostream& out, const Song& s) {
    return out << s.title << " (" << s.artist << ")";
}

int main() {
    // objekt predstavlja rezultat zadnje partije, prazan dok igrac ne odigra prvu
    Box<int> score;
    std::cout << std::boolalpha << score.is_empty() << '\n';
    std::cout << score.get_or(0) << '\n';
    score.set(120);
    std::cout << score.is_empty() << ' ' << score.get() << ' ' << score.get_or(0) << '\n';

    // objekt predstavlja pjesmu koja trenutno svira
    Box<Song> current(Song{"B.Y.O.B.", "SOAD"});
    std::cout << current.get() << '\n';
    current.set(Song{"Kalopsia", "QOTSA"});
    std::cout << current.get() << '\n';
    current.clear();
    std::cout << current.is_empty() << '\n';
    try {
        std::cout << current.get() << '\n';
    } catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
true
0
false 120 120
B.Y.O.B. (SOAD)
Kalopsia (QOTSA)
true
greska: kutija je prazna
*/
