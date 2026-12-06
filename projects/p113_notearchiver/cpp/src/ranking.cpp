#include "app.hpp"
using namespace std;

bool comesBefore(const Note *left, const Note *right) {
    if (left->score > right->score) {
        return true;
    }
    if (left->score < right->score) {
        return false;
    }
    return left->id < right->id;
}

void rankMatches(vector<Note *> &notes) {
    for (size_t index = 1; index < notes.size(); index += 1) {
        Note *key = notes[index];
        size_t position = index;
        while (position > 0 && comesBefore(key, notes[position - 1])) {
            notes[position] = notes[position - 1];
            position -= 1;
        }
        notes[position] = key;
    }
}
