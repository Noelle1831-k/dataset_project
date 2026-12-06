#include "app.hpp"

using namespace std;

namespace ranking {

static bool comesBefore(Puzzle *left, Puzzle *right) {
    int leftPct = analytics::completionPct(left);
    int rightPct = analytics::completionPct(right);
    if (leftPct != rightPct) {
        return leftPct > rightPct;
    }
    int leftFixed = analytics::countFixed(left);
    int rightFixed = analytics::countFixed(right);
    if (leftFixed != rightFixed) {
        return leftFixed > rightFixed;
    }
    return left->id < right->id;
}

vector<Puzzle *> rankPuzzles(const vector<Puzzle *> &puzzles) {
    vector<Puzzle *> ordered = puzzles;
    sort(ordered.begin(), ordered.end(), comesBefore);
    return ordered;
}

vector<Puzzle *> topK(const vector<Puzzle *> &puzzles, int limit) {
    vector<Puzzle *> selected;
    if (limit <= 0) {
        return selected;
    }
    vector<Puzzle *> ordered = rankPuzzles(puzzles);
    for (int index = 0; index < static_cast<int>(ordered.size()) && index < limit; index += 1) {
        selected.push_back(ordered[index]);
    }
    return selected;
}

int rankPosition(const vector<Puzzle *> &puzzles, const string &puzzleId) {
    vector<Puzzle *> ordered = rankPuzzles(puzzles);
    for (int index = 0; index < static_cast<int>(ordered.size()); index += 1) {
        if (ordered[index]->id == puzzleId) {
            return index + 1;
        }
    }
    return 0;
}

}
