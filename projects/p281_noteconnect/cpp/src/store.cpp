#include "app.hpp"

Store::Store() : notes(), link_count(0) {}

Note *Store::find(int note_id) {
    for (size_t index = 0; index < notes.size(); index += 1) {
        if (notes[index].id == note_id) {
            return &notes[index];
        }
    }
    return 0;
}

int Store::size() const {
    return static_cast<int>(notes.size());
}

bool Store::add_note(int note_id, const std::string &title, const std::string &tag, int score) {
    if (static_cast<int>(notes.size()) >= 200) {
        return false;
    }
    notes.push_back(Note(note_id, title, tag, score));
    return true;
}

std::vector<int> Store::remove_note(int note_id) {
    std::vector<int> removed;
    for (size_t index = 0; index < notes.size(); index += 1) {
        if (notes[index].id != note_id) {
            continue;
        }
        removed = notes[index].nbrs;
        for (size_t cursor = 0; cursor < removed.size(); cursor += 1) {
            Note *other = find(removed[cursor]);
            if (other == 0) {
                continue;
            }
            for (size_t pos = 0; pos < other->nbrs.size(); pos += 1) {
                if (other->nbrs[pos] == note_id) {
                    other->nbrs.erase(other->nbrs.begin() + static_cast<int>(pos));
                    break;
                }
            }
        }
        link_count -= static_cast<int>(removed.size());
        notes.erase(notes.begin() + static_cast<int>(index));
        return removed;
    }
    return removed;
}

bool Store::has_link(int first, int second) {
    Note *one = find(first);
    if (one == 0) {
        return false;
    }
    for (size_t index = 0; index < one->nbrs.size(); index += 1) {
        if (one->nbrs[index] == second) {
            return true;
        }
    }
    return false;
}

bool Store::add_link(int first, int second) {
    if (first == second || link_count >= 4000) {
        return false;
    }
    Note *one = find(first);
    Note *two = find(second);
    if (one == 0 || two == 0 || has_link(first, second)) {
        return false;
    }
    one->nbrs.push_back(second);
    std::sort(one->nbrs.begin(), one->nbrs.end());
    two->nbrs.push_back(first);
    std::sort(two->nbrs.begin(), two->nbrs.end());
    link_count += 1;
    return true;
}

bool Store::remove_link(int first, int second) {
    Note *one = find(first);
    Note *two = find(second);
    if (one == 0 || two == 0 || !has_link(first, second)) {
        return false;
    }
    for (size_t index = 0; index < one->nbrs.size(); index += 1) {
        if (one->nbrs[index] == second) {
            one->nbrs.erase(one->nbrs.begin() + static_cast<int>(index));
            break;
        }
    }
    for (size_t index = 0; index < two->nbrs.size(); index += 1) {
        if (two->nbrs[index] == first) {
            two->nbrs.erase(two->nbrs.begin() + static_cast<int>(index));
            break;
        }
    }
    link_count -= 1;
    return true;
}

int Store::degree(int note_id) {
    Note *note = find(note_id);
    return note == 0 ? 0 : static_cast<int>(note->nbrs.size());
}

std::vector<Note *> Store::all_notes() {
    std::vector<Note *> result;
    for (size_t index = 0; index < notes.size(); index += 1) {
        result.push_back(&notes[index]);
    }
    return result;
}
