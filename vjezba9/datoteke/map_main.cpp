// Program za testiranje: zadatak 5
// Strukturu Position, enum Tile, klasu Map i funkciju print napisite iznad funkcije main.
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Position {
    int x;
    int y;

    Position operator+(const Position& other) const {
        return {x + other.x, y + other.y};
    }
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Tile { Wall, Floor, Door };

class Map {
    int width_ = 0;
    int height_ = 0;
    std::vector<Tile> tiles_;

    std::size_t index(const Position& p) const {
        if (!contains(p))
            throw std::out_of_range("pozicija izvan mape");
        return static_cast<std::size_t>(p.y) * width_ + p.x;
    }

public:
    Map(const std::vector<std::string>& rows) {
        height_ = static_cast<int>(rows.size());
        width_ = rows.empty() ? 0 : static_cast<int>(rows[0].size());

        for (const std::string& row : rows) {
            if (static_cast<int>(row.size()) != width_)
                throw std::invalid_argument("retci mape nisu jednako dugi");
            for (char c : row) {
                switch (c) {
                    case '#': tiles_.push_back(Tile::Wall); break;
                    case '.': tiles_.push_back(Tile::Floor); break;
                    case 'D': tiles_.push_back(Tile::Door); break;
                    default:
                        throw std::invalid_argument(std::string("nepoznat znak u mapi: ") + c);
                }
            }
        }
    }

    int width() const { return width_; }
    int height() const { return height_; }

    bool contains(const Position& p) const {
        return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_;
    }

    Tile at(const Position& p) const { return tiles_[index(p)]; }

    void set(const Position& p, Tile t) { tiles_[index(p)] = t; }

    bool is_walkable(const Position& p) const {
        return contains(p) && at(p) != Tile::Wall;
    }
};

void print(const Map& map, const Position& player) {
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            Position p{x, y};
            char c;
            if (p == player) {
                c = '@';
            } else {
                switch (map.at(p)) {
                    case Tile::Wall:  c = '#'; break;
                    case Tile::Floor: c = '.'; break;
                    case Tile::Door:  c = 'D'; break;
                }
            }
            std::cout << c;
        }
        std::cout << '\n';
    }
}

int main() {
    Map map({
        "#######",
        "#.....#",
        "#.###.D",
        "#.....#",
        "#######"
    });

    const Position up{0, -1}, down{0, 1}, left{-1, 0}, right{1, 0};
    Position player{1, 1};
    print(map, player);

    // igrac pokusa napraviti ove korake; u zid ne moze
    std::vector<Position> moves = {up, left, down, down, right, right, right, right, up, right};
    for (Position m : moves) {
        Position next = player + m;
        if (map.is_walkable(next))
            player = next;
    }
    std::cout << "igrac je na (" << player.x << ", " << player.y << ")\n";

    map.set({3, 2}, Tile::Floor);        // srusen zid u sredini
    print(map, player);

    try {
        map.set({7, 2}, Tile::Floor);
    }
    catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }

    try {
        Map bad({"####", "#..", "####"});
    }
    catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
#######
#@....#
#.###.D
#.....#
#######
igrac je na (6, 2)
#######
#.....#
#.#.#.@
#.....#
#######
greska: pozicija izvan mape
greska: retci mape nisu jednako dugi
*/
