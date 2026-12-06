#include "app.hpp"

using namespace std;

namespace analytics {

int piecePoints(Puzzle *puzzle, int piece, int slot) {
    if (piece != slot) {
        return 0;
    }
    if (puzzle->rotations[piece] == 0) {
        return 100;
    }
    return 60;
}

int slotPoints(Puzzle *puzzle, int slot) {
    return piecePoints(puzzle, puzzle->slots[slot], slot);
}

int puzzlePoints(Puzzle *puzzle) {
    int total = 0;
    for (int slot = 0; slot < puzzle->n; slot += 1) {
        total += slotPoints(puzzle, slot);
    }
    return total;
}

int completionPct(Puzzle *puzzle) {
    int maximum = puzzle->n * 100;
    if (maximum == 0) {
        return 0;
    }
    return (puzzlePoints(puzzle) * 100) / maximum;
}

int countFixed(Puzzle *puzzle) {
    int fixed = 0;
    for (int slot = 0; slot < puzzle->n; slot += 1) {
        int piece = puzzle->slots[slot];
        if (piece == slot && puzzle->rotations[piece] == 0) {
            fixed += 1;
        }
    }
    return fixed;
}

int meanPct(const vector<Puzzle *> &puzzles) {
    if (puzzles.empty()) {
        return 0;
    }
    int total = 0;
    for (Puzzle *puzzle : puzzles) {
        total += completionPct(puzzle);
    }
    return total / static_cast<int>(puzzles.size());
}

int medianPct(const vector<Puzzle *> &puzzles) {
    if (puzzles.empty()) {
        return 0;
    }
    vector<int> values;
    for (Puzzle *puzzle : puzzles) {
        values.push_back(completionPct(puzzle));
    }
    sort(values.begin(), values.end());
    int middle = static_cast<int>(values.size()) / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

string statsLine(Store &store) {
    vector<Puzzle *> puzzles = store.all();
    int pieces = 0;
    int solved = 0;
    for (Puzzle *puzzle : puzzles) {
        pieces += puzzle->n;
        if (completionPct(puzzle) == 100) {
            solved += 1;
        }
    }
    return "STATS " + to_string(puzzles.size()) + " " +
           to_string(store.categories().size()) + " " + to_string(pieces) + " " +
           to_string(solved) + " " + to_string(meanPct(puzzles)) + " " +
           to_string(medianPct(puzzles));
}

}
