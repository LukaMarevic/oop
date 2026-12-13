#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>

int main() {
    std::ifstream in("../../../../Downloads/datoteke (6)/datoteke/bodovi.txt");
    if (!in) {
        std::cout << "ne mogu otvoriti bodovi.txt\n";
        return 1;
    }

    std::vector<int> points{std::istream_iterator<int>(in), std::istream_iterator<int>()};

    if (points.empty()) {
        std::cout << "nema bodova\n";
        return 1;
    }

    bool valid = std::all_of(points.begin(), points.end(),
                             [](int p) { return p >= 0 && p <= 100; });
    if (!valid) {
        std::cout << "neispravni bodovi (moraju biti od 0 do 100)\n";
        return 1;
    }

    double average = std::accumulate(points.begin(), points.end(), 0.0) / points.size();

    auto passed = std::count_if(points.begin(), points.end(),
                                [](int p) { return p >= 50; });

    int best = *std::max_element(points.begin(), points.end());

    std::cout << "studenata: " << points.size() << '\n';
    std::cout << "prosjek: " << average << '\n';
    std::cout << "prolaz: " << passed << '\n';
    std::cout << "najbolji: " << best << '\n';

    std::ofstream out("prolaz.txt");
    std::copy_if(points.begin(), points.end(),
                 std::ostream_iterator<int>(out, "\n"),
                 [](int p) { return p >= 50; });
}
