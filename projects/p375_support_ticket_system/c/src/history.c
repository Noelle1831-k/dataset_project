#include "app.h"

void history_init(History *hist, int limit) {
    hist->count = 0;
    hist->start = 0;
    hist->limit = limit;
}

void history_record(History *hist, const Ticket *snapshot, int count) {
    int slot = 0;
    int index = 0;
    if (hist->count < hist->limit) {
        slot = (hist->start + hist->count) % hist->limit;
        hist->count += 1;
    } else {
        slot = hist->start;
        hist->start = (hist->start + 1) % hist->limit;
    }
    while (index < count) {
        hist->frames[slot][index] = snapshot[index];
        index += 1;
    }
    hist->counts[slot] = count;
}

int history_undo(History *hist, Ticket *snapshot) {
    int slot = 0;
    int count = 0;
    int index = 0;
    if (hist->count == 0) {
        return -1;
    }
    slot = (hist->start + hist->count - 1) % hist->limit;
    count = hist->counts[slot];
    while (index < count) {
        snapshot[index] = hist->frames[slot][index];
        index += 1;
    }
    hist->count -= 1;
    return count;
}

int history_size(const History *hist) {
    return hist->count;
}
