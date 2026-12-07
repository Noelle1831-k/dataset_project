#include "app.hpp"

#include <algorithm>

using namespace std;

int Event::duration() const {
    return end - start;
}

int Store::count() const {
    return static_cast<int>(events.size());
}

Event *Store::find(int ident) {
    for (size_t index = 0; index < events.size(); index += 1) {
        if (events[index].ident == ident) {
            return &events[index];
        }
    }
    return nullptr;
}

const Event *Store::find(int ident) const {
    for (size_t index = 0; index < events.size(); index += 1) {
        if (events[index].ident == ident) {
            return &events[index];
        }
    }
    return nullptr;
}

bool Store::contains(int ident) const {
    return find(ident) != nullptr;
}

bool Store::add_event(const Event &event) {
    if (contains(event.ident)) {
        return false;
    }
    events.push_back(event);
    return true;
}

bool Store::replace_event(const Event &event) {
    Event *slot = find(event.ident);
    if (slot == nullptr) {
        return false;
    }
    *slot = event;
    return true;
}

bool Store::remove_event(int ident) {
    for (size_t index = 0; index < events.size(); index += 1) {
        if (events[index].ident == ident) {
            events.erase(events.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

vector<Event> Store::all_events() const {
    vector<Event> ordered = events;
    sort(ordered.begin(), ordered.end(), [](const Event &left, const Event &right) {
        return left.ident < right.ident;
    });
    return ordered;
}
