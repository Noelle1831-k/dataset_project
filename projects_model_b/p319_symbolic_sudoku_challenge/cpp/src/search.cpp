#include "common.hpp"
using namespace std;
using namespace engine;

static vector<pair<int, int>> empty_coordinates(const Registry &registry) {
    vector<pair<int, int>> found;
    for (int row = 1; row <= 9; ++row) {
        for (int col = 1; col <= 9; ++col) {
            if (registry.value_at(row, col) == 0) found.push_back({row, col});
        }
    }
    return found;
}

int engine::total_candidates(const Registry &registry) {
    int total = 0;
    for (const auto &coordinate : empty_coordinates(registry)) {
        total += static_cast<int>(registry.candidate_values(coordinate.first, coordinate.second).size());
    }
    return total;
}

optional<Hint> engine::best_hint(const Registry &registry) {
    optional<Hint> best;
    for (const auto &coordinate : empty_coordinates(registry)) {
        vector<int> values = registry.candidate_values(coordinate.first, coordinate.second);
        if (values.empty()) continue;
        int count = static_cast<int>(values.size());
        bool wins = !best || count < best->candidates ||
                    (count == best->candidates && (coordinate.first < best->row ||
                     (coordinate.first == best->row && coordinate.second < best->col)));
        if (wins) best = Hint{coordinate.first, coordinate.second, values.front(), count};
    }
    return best;
}

vector<Hint> engine::rank_empty_cells(const Registry &registry) {
    vector<Hint> ranked;
    for (const auto &coordinate : empty_coordinates(registry)) {
        vector<int> values = registry.candidate_values(coordinate.first, coordinate.second);
        if (!values.empty()) {
            ranked.push_back(Hint{coordinate.first, coordinate.second, values.front(),
                                  static_cast<int>(values.size())});
        }
    }
    sort(ranked.begin(), ranked.end(), [](const Hint &left, const Hint &right) {
        if (left.candidates != right.candidates) return left.candidates < right.candidates;
        if (left.row != right.row) return left.row < right.row;
        return left.col < right.col;
    });
    return ranked;
}
