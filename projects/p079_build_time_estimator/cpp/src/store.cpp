#include "app.hpp"

Item::Item() : modules(0), loc(0), complexity(1), team(1) {}

Item::Item(const std::string &ident, ll mods, ll lines, ll level, ll people)
    : id(ident), modules(mods), loc(lines), complexity(level), team(people) {}

Action::Action() : field(-1), old_value(0), has_snapshot(false) {}

Store init_store() {
    Store store;
    store.order = 0;
    return store;
}

Item *find_item(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == id) {
            return &store.items[i];
        }
    }
    return NULL;
}

Item *add_item(Store &store, const std::string &id, ll modules, ll loc,
               ll complexity, ll team) {
    if (find_item(store, id) != NULL) {
        return NULL;
    }
    store.items.push_back(Item(id, modules, loc, complexity, team));
    store.order += 1;
    return &store.items.back();
}

Item *restore_item(Store &store, const Item &snapshot) {
    if (find_item(store, snapshot.id) != NULL) {
        return NULL;
    }
    store.items.push_back(snapshot);
    store.order += 1;
    return &store.items.back();
}

bool remove_item(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == id) {
            store.items.erase(store.items.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

ll field_value(const Item &item, int index) {
    if (index == 0) {
        return item.modules;
    }
    if (index == 1) {
        return item.loc;
    }
    if (index == 2) {
        return item.complexity;
    }
    if (index == 3) {
        return item.team;
    }
    return -1;
}

void set_field(Item &item, int index, ll value) {
    if (index == 0) {
        item.modules = value;
    } else if (index == 1) {
        item.loc = value;
    } else if (index == 2) {
        item.complexity = value;
    } else if (index == 3) {
        item.team = value;
    }
}
