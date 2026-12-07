#include "app.hpp"

namespace jigsaw {

History::History() {
    totalRecords = 0;
    lastKind = "NONE";
}

void History::clear() {
    entries.clear();
    lastKind = "NONE";
}

std::size_t History::size() const {
    return entries.size();
}

void History::recordPlace(int pid, int slot, int rot) {
    HistoryEntry entry;
    entry.kind = ACTION_PLACE;
    entry.pid = pid;
    entry.slot = slot;
    entry.rot = rot;
    entries.push_back(entry);
    totalRecords += 1;
    lastKind = "PLACE";
}

void History::recordRotate(int pid, int oldRot) {
    HistoryEntry entry;
    entry.kind = ACTION_ROTATE;
    entry.pid = pid;
    entry.slot = -1;
    entry.rot = oldRot;
    entries.push_back(entry);
    totalRecords += 1;
    lastKind = "ROTATE";
}

void History::recordHint(int pid) {
    HistoryEntry entry;
    entry.kind = ACTION_HINT;
    entry.pid = pid;
    entry.slot = -1;
    entry.rot = 0;
    entries.push_back(entry);
    totalRecords += 1;
    lastKind = "HINT";
}

bool History::pop(HistoryEntry &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

int History::replay(Board &board, int count) {
    int reverted = 0;
    int remaining = count;
    while (remaining > 0) {
        HistoryEntry entry;
        if (!pop(entry)) {
            break;
        }
        if (entry.kind == ACTION_PLACE) {
            reversePlace(board, entry);
        } else if (entry.kind == ACTION_ROTATE) {
            reverseRotate(board, entry);
        } else if (entry.kind == ACTION_HINT) {
            // Hints are reversible no-ops but still consume undo budget.
        } else {
            continue;
        }
        reverted += 1;
        remaining -= 1;
    }
    return reverted;
}

}  // namespace jigsaw
