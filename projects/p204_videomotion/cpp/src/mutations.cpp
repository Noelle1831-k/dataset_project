#include "app.hpp"

using namespace std;

Mutations::Mutations(Store &target, History &log) : store(target), history(log) {}

bool Mutations::add(int ident, int start, int end, int score) {
    if (store.contains(ident)) {
        return false;
    }
    Event event;
    event.ident = ident;
    event.start = start;
    event.end = end;
    event.score = score;
    store.add_event(event);
    history.record_add(event);
    return true;
}

bool Mutations::update(int ident, int start, int end, int score) {
    Event *slot = store.find(ident);
    if (slot == nullptr) {
        return false;
    }
    Event previous = *slot;
    Event event;
    event.ident = ident;
    event.start = start;
    event.end = end;
    event.score = score;
    store.replace_event(event);
    history.record_update(previous, event);
    return true;
}

bool Mutations::remove(int ident) {
    Event *slot = store.find(ident);
    if (slot == nullptr) {
        return false;
    }
    Event previous = *slot;
    store.remove_event(ident);
    history.record_delete(previous);
    return true;
}

int Mutations::undo() {
    return history.undo(store);
}
