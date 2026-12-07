#include "app.hpp"

using namespace std;

History::History() {
    capacity = 5000;
}

size_t History::depth() const {
    return frames.size();
}

void History::record(const Record &rec) {
    if (capacity == 0) {
        return;
    }
    if (frames.size() >= capacity) {
        frames.erase(frames.begin());
    }
    frames.push_back(rec);
}

int History::revert_update(Store &store, const Record &rec) {
    Offer *offer = store.get(rec.id);
    if (offer == NULL || !rec.has_before) {
        return 0;
    }
    offer->base = rec.before.base;
    offer->ship = rec.before.ship;
    offer->coupon = rec.before.coupon;
    offer->stock = rec.before.stock;
    offer->rating = rec.before.rating;
    return 1;
}

int History::revert_add(Store &store, const Record &rec) {
    if (store.get(rec.id) == NULL) {
        return 0;
    }
    store.remove(rec.id, NULL);
    return 1;
}

int History::revert_delete(Store &store, const Record &rec) {
    if (store.get(rec.id) != NULL) {
        return 0;
    }
    if (!rec.has_before) {
        return 0;
    }
    if (store.full()) {
        return 0;
    }
    store.put(rec.before);
    return 1;
}

int History::undo(Store &store, int count) {
    int applied = 0;
    int steps = 0;
    while (steps < count && !frames.empty()) {
        Record rec = frames.back();
        frames.pop_back();
        steps += 1;
        if (rec.kind == "update") {
            applied += revert_update(store, rec);
        } else if (rec.kind == "add") {
            applied += revert_add(store, rec);
        } else if (rec.kind == "delete") {
            applied += revert_delete(store, rec);
        }
    }
    return applied;
}

string History::describe() const {
    if (frames.empty()) {
        return "-";
    }
    const Record &rec = frames.back();
    return rec.kind + ":" + rec.id;
}
