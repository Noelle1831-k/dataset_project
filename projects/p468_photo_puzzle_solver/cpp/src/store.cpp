#include "app.hpp"

using namespace std;

Action::Action(const string &kindValue, int firstValue, int secondValue, int degreeValue)
    : kind(kindValue), first(firstValue), second(secondValue), degrees(degreeValue) {
}

Hint::Hint(const string &kindValue, int firstValue, int secondValue, int gainValue)
    : kind(kindValue), first(firstValue), second(secondValue), gain(gainValue) {
}

Puzzle::Puzzle(const string &idValue, const string &categoryValue,
               int rowValue, int colValue, int seedValue)
    : id(idValue), category(categoryValue), rows(rowValue), cols(colValue) {
    n = rows * cols;
    for (int index = 0; index < n; index += 1) {
        slots.push_back(index);
        rotations.push_back(0);
    }
    long long state = (seedValue % LCG_MOD) + 1;
    for (int index = n - 1; index > 0; index -= 1) {
        state = (state * LCG_MULT) % LCG_MOD;
        int swapAt = static_cast<int>(state % (index + 1));
        int saved = slots[index];
        slots[index] = slots[swapAt];
        slots[swapAt] = saved;
    }
    for (int piece = 0; piece < n; piece += 1) {
        state = (state * LCG_MULT) % LCG_MOD;
        rotations[piece] = static_cast<int>(state % 4) * 90;
    }
    if (n > 1 && isIdentity()) {
        int saved = slots[0];
        slots[0] = slots[1];
        slots[1] = saved;
    }
}

bool Puzzle::isIdentity() const {
    for (int slot = 0; slot < n; slot += 1) {
        if (slots[slot] != slot || rotations[slots[slot]] != 0) {
            return false;
        }
    }
    return true;
}

bool Store::exists(const string &puzzleId) const {
    return puzzles.find(puzzleId) != puzzles.end();
}

bool Store::add(const Puzzle &puzzle) {
    if (exists(puzzle.id)) {
        return false;
    }
    puzzles.emplace(puzzle.id, puzzle);
    return true;
}

Puzzle *Store::get(const string &puzzleId) {
    map<string, Puzzle>::iterator found = puzzles.find(puzzleId);
    if (found == puzzles.end()) {
        return nullptr;
    }
    return &found->second;
}

vector<Puzzle *> Store::all() {
    vector<Puzzle *> result;
    for (map<string, Puzzle>::iterator it = puzzles.begin(); it != puzzles.end(); ++it) {
        result.push_back(&it->second);
    }
    return result;
}

vector<string> Store::categories() {
    vector<string> result;
    for (map<string, Puzzle>::iterator it = puzzles.begin(); it != puzzles.end(); ++it) {
        if (result.empty() || result.back() != it->second.category) {
            bool present = false;
            for (const string &name : result) {
                if (name == it->second.category) {
                    present = true;
                    break;
                }
            }
            if (!present) {
                result.push_back(it->second.category);
            }
        }
    }
    sort(result.begin(), result.end());
    return result;
}

int Store::count() const {
    return static_cast<int>(puzzles.size());
}
