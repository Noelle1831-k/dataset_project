#include "app.hpp"

#include <string>

std::string mutation_add(Store& store, History& history, const ShotInput& values) {
    if (store_find(store, values.id) != nullptr) {
        return "DUP_ID";
    }
    Shot shot;
    shot.id = values.id;
    shot.player = values.player;
    shot.type = values.type;
    shot.distance = values.distance;
    shot.made = values.made;
    shot.seq = store_next_sequence(store);
    if (!store_insert(store, shot)) {
        return "FULL";
    }
    Shot empty;
    history_record(history, "ADD", shot.id, empty);
    return "";
}

std::string mutation_update(Store& store, History& history, const ShotInput& values) {
    Shot* current = store_find_mut(store, values.id);
    if (current == nullptr) {
        return "NOT_FOUND";
    }
    Shot previous = *current;
    current->player = values.player;
    current->type = values.type;
    current->distance = values.distance;
    current->made = values.made;
    history_record(history, "UPDATE", current->id, previous);
    return "";
}

std::string mutation_delete(Store& store, History& history, const std::string& id) {
    const Shot* found = store_find(store, id);
    if (found == nullptr) {
        return "NOT_FOUND";
    }
    Shot previous = *found;
    store_remove(store, id);
    history_record(history, "DEL", id, previous);
    return "";
}
