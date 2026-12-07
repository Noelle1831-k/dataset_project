#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::capacity() const {
    return engine::capacity(rows, cols);
}

i64 Registry::clipCount() const {
    return static_cast<i64>(clips.size());
}

i64 Registry::cellCount() const {
    return static_cast<i64>(cells.size());
}

bool Registry::hasClip(const string &clipId) const {
    return clips.find(clipId) != clips.end();
}

const Clip *Registry::findClip(const string &clipId) const {
    auto it = clips.find(clipId);
    if (it == clips.end()) {
        return nullptr;
    }
    return &it->second;
}

void Registry::addClip(const Clip &clip) {
    clips[clip.id] = clip;
}

i64 Registry::cellOf(const string &clipId) const {
    for (auto it = cells.begin(); it != cells.end(); ++it) {
        if (it->second == clipId) {
            return it->first;
        }
    }
    return -1;
}

bool Registry::dropClip(const string &clipId) {
    if (!hasClip(clipId)) {
        return false;
    }
    clips.erase(clipId);
    for (auto it = cells.begin(); it != cells.end();) {
        if (it->second == clipId) {
            it = cells.erase(it);
        } else {
            ++it;
        }
    }
    return true;
}

i64 Registry::place(i64 index, const string &clipId) {
    i64 previous = cellOf(clipId);
    if (previous >= 0 && previous != index) {
        cells.erase(previous);
    }
    cells[index] = clipId;
    return previous;
}

i64 Registry::resize(i64 newRows, i64 newCols) {
    rows = newRows;
    cols = newCols;
    i64 limit = capacity();
    i64 dropped = 0;
    for (auto it = cells.begin(); it != cells.end();) {
        if (it->first >= limit) {
            it = cells.erase(it);
            dropped += 1;
        } else {
            ++it;
        }
    }
    return dropped;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.clips = clips;
    snap.rows = rows;
    snap.cols = cols;
    snap.cells = cells;
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    clips = snap.clips;
    rows = snap.rows;
    cols = snap.cols;
    cells = snap.cells;
}
