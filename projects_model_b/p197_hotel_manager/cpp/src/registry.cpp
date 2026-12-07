#include "common.hpp"

using namespace std;
using namespace engine;

Booking *Registry::find(const string &id) {
    for (Booking &booking : records) {
        if (booking.id == id) {
            return &booking;
        }
    }
    return nullptr;
}

bool Registry::contains(const string &id) {
    return find(id) != nullptr;
}

void Registry::append(const Booking &booking) {
    records.push_back(booking);
}

vector<Booking *> Registry::active() {
    vector<Booking *> selected;
    for (Booking &booking : records) {
        if (booking.status == Status::Active) {
            selected.push_back(&booking);
        }
    }
    return selected;
}

int Registry::used_rooms(const string &kind) {
    int count = 0;
    for (Booking *booking : active()) {
        if (booking->kind == kind) {
            ++count;
        }
    }
    return count;
}

int Registry::status_count(Status status) const {
    int count = 0;
    for (const Booking &booking : records) {
        if (booking.status == status) {
            ++count;
        }
    }
    return count;
}
