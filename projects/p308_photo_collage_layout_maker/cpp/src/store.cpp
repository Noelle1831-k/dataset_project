#include "app.hpp"

using namespace std;

State newState() {
    State state;
    state.ready = false;
    state.cw = 0;
    state.ch = 0;
    return state;
}

void resetState(State &state, int cw, int ch) {
    state.ready = true;
    state.cw = cw;
    state.ch = ch;
    state.items.clear();
    state.hist.clear();
}

int itemCount(const State &state) {
    return static_cast<int>(state.items.size());
}

int findIndex(const State &state, const string &pid) {
    int i = 0;
    while (i < static_cast<int>(state.items.size())) {
        if (state.items[i].id == pid) {
            return i;
        }
        i += 1;
    }
    return -1;
}

bool overlaps(const State &state, int x, int y, int w, int h, const string &ignoreId) {
    int i = 0;
    while (i < static_cast<int>(state.items.size())) {
        const Item &it = state.items[i];
        if (it.id != ignoreId) {
            if (x < it.x + it.w && it.x < x + w) {
                if (y < it.y + it.h && it.y < y + h) {
                    return true;
                }
            }
        }
        i += 1;
    }
    return false;
}

bool fitPosition(const State &state, int w, int h, int &outX, int &outY) {
    int yy = 0;
    while (yy < state.ch) {
        if (yy + h > state.ch) {
            break;
        }
        int xx = 0;
        while (xx < state.cw) {
            if (xx + w > state.cw) {
                break;
            }
            if (!overlaps(state, xx, yy, w, h, string())) {
                outX = xx;
                outY = yy;
                return true;
            }
            xx += 1;
        }
        yy += 1;
    }
    return false;
}

Item makeItem(const string &pid, int x, int y, int w, int h) {
    Item item;
    item.id = pid;
    item.x = x;
    item.y = y;
    item.w = w;
    item.h = h;
    item.border = 0;
    item.effect = 0;
    return item;
}

void appendItem(State &state, const Item &item) {
    state.items.push_back(item);
}

void removeAt(State &state, int idx) {
    state.items.erase(state.items.begin() + idx);
}

vector<Item> cloneItems(const State &state) {
    return state.items;
}

void restoreItems(State &state, const vector<Item> &snaps) {
    state.items = snaps;
}
