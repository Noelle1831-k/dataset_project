#include "app.hpp"

History::History() {
    entries = std::vector<Entry>();
    marks = std::vector<int>();
    mark_limit = 1024;
}

void History::begin() {
    marks.push_back(static_cast<int>(entries.size()));
    if (static_cast<int>(marks.size()) > mark_limit) {
        int cut = marks[1];
        entries.erase(entries.begin(), entries.begin() + cut);
        std::vector<int> shifted;
        std::size_t index = 1;
        while (index < marks.size()) {
            shifted.push_back(marks[index] - cut);
            ++index;
        }
        marks = shifted;
    }
}

void History::record_add(const std::string &fid) {
    Entry entry = {1, fid, 0, 0, 0};
    entries.push_back(entry);
}

void History::record_move(const std::string &fid, int old_x, int old_y) {
    Entry entry = {2, fid, old_x, old_y, 0};
    entries.push_back(entry);
}

void History::record_lum(const std::string &fid, int old_lum) {
    Entry entry = {3, fid, 0, 0, old_lum};
    entries.push_back(entry);
}

int History::depth() const {
    return static_cast<int>(marks.size());
}

int History::undo(Store &store) {
    if (marks.empty()) {
        return -1;
    }
    int cut = marks.back();
    marks.pop_back();
    int replayed = 0;
    while (static_cast<int>(entries.size()) > cut) {
        Entry entry = entries.back();
        entries.pop_back();
        ++replayed;
        if (entry.kind == 1) {
            store.erase(entry.fid);
            continue;
        }
        Frame *frame = store.find(entry.fid);
        if (frame == nullptr) {
            continue;
        }
        if (entry.kind == 2) {
            frame->x = entry.old_x;
            frame->y = entry.old_y;
        } else if (entry.kind == 3) {
            frame->lum = entry.old_lum;
        }
    }
    return replayed;
}
