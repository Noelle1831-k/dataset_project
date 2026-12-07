#include "app.hpp"

int compareRank(const Note &left, const Note &right) {
    if (left.score > right.score) {
        return -1;
    }
    if (left.score < right.score) {
        return 1;
    }
    if (left.id < right.id) {
        return -1;
    }
    if (left.id > right.id) {
        return 1;
    }
    return 0;
}

void insertRanked(std::vector<Note> &ranked, const Note &note) {
    int position = 0;
    while (position < static_cast<int>(ranked.size())) {
        if (compareRank(note, ranked[position]) < 0) {
            break;
        }
        position += 1;
    }
    ranked.insert(ranked.begin() + position, note);
}

std::vector<Note> rankNotes(const Store &store) {
    std::vector<Note> ranked;
    for (const Note &note : store.notes) {
        insertRanked(ranked, note);
    }
    return ranked;
}

std::vector<Note> topNotes(const Store &store, int count) {
    std::vector<Note> ranked = rankNotes(store);
    if (count >= static_cast<int>(ranked.size())) {
        return ranked;
    }
    ranked.resize(count);
    return ranked;
}
