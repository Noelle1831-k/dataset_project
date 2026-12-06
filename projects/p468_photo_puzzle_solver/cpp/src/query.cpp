#include "app.hpp"

using namespace std;

namespace query {

vector<Puzzle *> selectCategory(Store &store, const string &category) {
    vector<Puzzle *> chosen;
    for (Puzzle *puzzle : store.all()) {
        if (category == "*" || puzzle->category == category) {
            chosen.push_back(puzzle);
        }
    }
    return chosen;
}

vector<string> listLines(Store &store, const string &category, int limit) {
    vector<Puzzle *> chosen = selectCategory(store, category);
    vector<Puzzle *> ordered = ranking::rankPuzzles(chosen);
    int shown = static_cast<int>(ordered.size());
    if (limit >= 0 && limit < shown) {
        shown = limit;
    }
    vector<string> lines;
    lines.push_back("LIST " + category + " " + to_string(shown));
    for (int index = 0; index < shown; index += 1) {
        Puzzle *puzzle = ordered[index];
        int fixed = analytics::countFixed(puzzle);
        int pct = analytics::completionPct(puzzle);
        lines.push_back("ITEM " + to_string(index + 1) + " " + puzzle->id + " " +
                        to_string(pct) + " " + to_string(fixed) + " " +
                        to_string(puzzle->n));
    }
    return lines;
}

vector<Puzzle *> findPuzzlesByPrefix(Store &store, const string &prefix) {
    vector<Puzzle *> result;
    for (Puzzle *puzzle : store.all()) {
        if (puzzle->id.compare(0, prefix.size(), prefix) == 0) {
            result.push_back(puzzle);
        }
    }
    return result;
}

}
