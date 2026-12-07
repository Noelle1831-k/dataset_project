#include "app.hpp"

using namespace std;

long long Item::total() const {
    return (long long)qty * (long long)value;
}

string Item::status() const {
    if (expires > 0) {
        return "ACTIVE";
    }
    return "EXPIRED";
}

Store::Store() {
    revision = 0;
}

int Store::find(int item_id) const {
    int lo = 0;
    int hi = (int)items.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (items[mid].id == item_id) {
            return mid;
        }
        if (items[mid].id < item_id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

bool Store::has(int item_id) const {
    return find(item_id) >= 0;
}

Item *Store::get(int item_id) {
    int pos = find(item_id);
    if (pos < 0) {
        return NULL;
    }
    return &items[pos];
}

const Item *Store::peek(int item_id) const {
    int pos = find(item_id);
    if (pos < 0) {
        return NULL;
    }
    return &items[pos];
}

void Store::put(const Item &item) {
    int pos = 0;
    while (pos < (int)items.size() && items[pos].id < item.id) {
        pos += 1;
    }
    items.insert(items.begin() + pos, item);
    revision += 1;
}

bool Store::drop(int item_id) {
    int pos = find(item_id);
    if (pos < 0) {
        return false;
    }
    items.erase(items.begin() + pos);
    revision += 1;
    return true;
}

bool Store::atCapacity() const {
    return (int)items.size() >= MAX_ITEMS;
}

int Store::size() const {
    return (int)items.size();
}

vector<int> Store::ids() const {
    vector<int> out;
    for (int i = 0; i < (int)items.size(); i++) {
        out.push_back(items[i].id);
    }
    return out;
}

long long Store::totalValue() const {
    long long acc = 0;
    for (int i = 0; i < (int)items.size(); i++) {
        acc += items[i].total();
    }
    return acc;
}

long long Store::totalQty() const {
    long long acc = 0;
    for (int i = 0; i < (int)items.size(); i++) {
        acc += items[i].qty;
    }
    return acc;
}

int Store::countExpired() const {
    int n = 0;
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].expires == 0) {
            n += 1;
        }
    }
    return n;
}
