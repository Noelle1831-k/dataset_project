#include "app.hpp"

bool note_less(const Note *left, const Note *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    int left_degree = static_cast<int>(left->nbrs.size());
    int right_degree = static_cast<int>(right->nbrs.size());
    if (left_degree != right_degree) {
        return left_degree > right_degree;
    }
    return left->id < right->id;
}

std::vector<Note *> sort_notes(const std::vector<Note *> &notes) {
    std::vector<Note *> ordered = notes;
    for (size_t index = 1; index < ordered.size(); index += 1) {
        Note *current = ordered[index];
        size_t cursor = index;
        while (cursor > 0 && note_less(current, ordered[cursor - 1])) {
            ordered[cursor] = ordered[cursor - 1];
            cursor -= 1;
        }
        ordered[cursor] = current;
    }
    return ordered;
}

std::vector<Note *> top_k(const std::vector<Note *> &notes, int limit) {
    std::vector<Note *> ordered = sort_notes(notes);
    if (limit <= 0 || ordered.empty()) {
        return std::vector<Note *>();
    }
    int count = limit;
    if (count > static_cast<int>(ordered.size())) {
        count = static_cast<int>(ordered.size());
    }
    return std::vector<Note *>(ordered.begin(), ordered.begin() + count);
}
