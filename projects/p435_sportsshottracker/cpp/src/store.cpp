#include "app.hpp"

#include <string>
#include <vector>

void store_init(Store& store) {
    store.shots.clear();
    store.next_seq = 1;
}

const Shot* store_find(const Store& store, const std::string& id) {
    for (const Shot& shot : store.shots) {
        if (shot.id == id) {
            return &shot;
        }
    }
    return nullptr;
}

Shot* store_find_mut(Store& store, const std::string& id) {
    for (Shot& shot : store.shots) {
        if (shot.id == id) {
            return &shot;
        }
    }
    return nullptr;
}

bool store_insert(Store& store, const Shot& shot) {
    if (store_find(store, shot.id) != nullptr) {
        return false;
    }
    store.shots.push_back(shot);
    return true;
}

bool store_remove(Store& store, const std::string& id) {
    for (std::size_t index = 0; index < store.shots.size(); index += 1) {
        if (store.shots[index].id == id) {
            store.shots.erase(store.shots.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}

void store_restore(Store& store, const Shot& shot) {
    for (Shot& current : store.shots) {
        if (current.id == shot.id) {
            current = shot;
            return;
        }
    }
    store.shots.push_back(shot);
}

std::vector<Shot> store_active(const Store& store) {
    return store.shots;
}

int store_next_sequence(Store& store) {
    int value = store.next_seq;
    store.next_seq += 1;
    return value;
}

std::string type_name(int type) {
    if (type == 1) {
        return "3PT";
    }
    if (type == 2) {
        return "FT";
    }
    return "2PT";
}

int points_for_type(int type) {
    if (type == 1) {
        return 3;
    }
    if (type == 2) {
        return 1;
    }
    return 2;
}

int zone_index(int distance) {
    if (distance <= 3) {
        return 0;
    }
    if (distance <= 15) {
        return 1;
    }
    if (distance <= 23) {
        return 2;
    }
    return 3;
}
