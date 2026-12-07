#include "app.hpp"

void history_push(History &h, const Kingdom &k) {
    if (static_cast<int>(h.items.size()) >= 64) {
        h.items.erase(h.items.begin());
    }
    h.items.push_back(k);
}

int history_depth(const History &h) {
    return static_cast<int>(h.items.size());
}

int history_undo(History &h, Kingdom &k, int steps) {
    int available = static_cast<int>(h.items.size());
    if (available == 0) {
        return 0;
    }
    int count = steps < available ? steps : available;
    int done = 0;
    while (done < count) {
        k = h.items.back();
        h.items.pop_back();
        done += 1;
    }
    return count;
}
