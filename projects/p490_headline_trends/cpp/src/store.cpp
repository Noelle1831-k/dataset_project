#include "app.hpp"
using namespace std;

void store_init(Globals &g) {
    g.items.clear();
    g.clock = 0;
}

Item *find_item(Globals &g, const string &ident) {
    for (size_t i = 0; i < g.items.size(); i += 1) {
        if (g.items[i].ident == ident) {
            return &g.items[i];
        }
    }
    return NULL;
}

void insert_item(Globals &g, const Item &item) {
    Item *existing = find_item(g, item.ident);
    if (existing != NULL) {
        *existing = item;
        return;
    }
    g.items.push_back(item);
}

bool remove_item(Globals &g, const string &ident) {
    for (size_t i = 0; i < g.items.size(); i += 1) {
        if (g.items[i].ident == ident) {
            g.items.erase(g.items.begin() + (long) i);
            return true;
        }
    }
    return false;
}

long long tick(Globals &g) {
    g.clock += 1;
    return g.clock;
}
