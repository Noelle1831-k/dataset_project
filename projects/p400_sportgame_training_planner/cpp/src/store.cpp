#include "app.hpp"

Item::Item() : item_id(0), name(""), sets(0), reps(0), load(0) {
}

Item::Item(int id, const string &label, int s, int r, int l)
    : item_id(id), name(label), sets(s), reps(r), load(l) {
}

int Item::volume() const {
    return sets * reps;
}

int Item::tonnage() const {
    return sets * reps * load;
}

int Item::cost() const {
    return (sets * reps * (50 + load)) / 100;
}

string Item::render() const {
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "ITEM %d %s %d %d %d %d",
             item_id, name.c_str(), sets, reps, load, cost());
    return string(buffer);
}

Store::Store() : ready(false), athlete(""), sport(""), capacity(0), next_id(1) {
}

void Store::reset(const string &who, const string &what, int cap) {
    ready = true;
    athlete = who;
    sport = what;
    capacity = cap;
    next_id = 1;
    items.clear();
}

int Store::index_of(int item_id) const {
    int pos = 0;
    while (pos < (int)items.size()) {
        if (items[pos].item_id == item_id) {
            return pos;
        }
        pos += 1;
    }
    return -1;
}

void Store::insert_item(const Item &item) {
    int pos = 0;
    while (pos < (int)items.size() && items[pos].item_id < item.item_id) {
        pos += 1;
    }
    items.insert(items.begin() + pos, item);
    if (item.item_id >= next_id) {
        next_id = item.item_id + 1;
    }
}

Item Store::remove_at(int pos) {
    Item removed = items[pos];
    items.erase(items.begin() + pos);
    return removed;
}

int Store::used_cost() const {
    int total = 0;
    for (size_t index = 0; index < items.size(); index += 1) {
        total += items[index].cost();
    }
    return total;
}
