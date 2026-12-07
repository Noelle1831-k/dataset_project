#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

HotelState::HotelState() {
    this->reset(0, 0);
}

void HotelState::reset(long long roomCount, long long startCapital) {
    this->capital = startCapital;
    this->revenue = 0;
    this->guests = 0;
    this->staff.clear();
    this->rooms.clear();
    this->bookings.clear();
    this->nextBooking = 1;
    for (long long i = 0; i < roomCount; ++i) {
        Room room;
        room.id = "R" + to_string(i + 1);
        room.klass = "STD";
        room.base = 100;
        room.state = "FREE";
        room.booking = "";
        this->rooms.push_back(room);
    }
}

Room *HotelState::findRoom(const string &rid) {
    for (size_t i = 0; i < this->rooms.size(); ++i) {
        if (this->rooms[i].id == rid) {
            return &this->rooms[i];
        }
    }
    return NULL;
}

Booking *HotelState::findBooking(const string &bid) {
    for (size_t i = 0; i < this->bookings.size(); ++i) {
        if (this->bookings[i].id == bid) {
            return &this->bookings[i];
        }
    }
    return NULL;
}

Staff *HotelState::findStaff(const string &name) {
    for (size_t i = 0; i < this->staff.size(); ++i) {
        if (this->staff[i].name == name) {
            return &this->staff[i];
        }
    }
    return NULL;
}

long long HotelState::occupiedCount() const {
    long long total = 0;
    for (size_t i = 0; i < this->rooms.size(); ++i) {
        if (this->rooms[i].state == "OCC") {
            total += 1;
        }
    }
    return total;
}

long long HotelState::freeRoomCount() const {
    long long total = 0;
    for (size_t i = 0; i < this->rooms.size(); ++i) {
        if (this->rooms[i].state != "OCC") {
            total += 1;
        }
    }
    return total;
}

long long HotelState::nightlyPrice(const Room &room) const {
    long long mult = 100;
    if (room.klass == "SUP") {
        mult = 160;
    } else if (room.klass == "DLX") {
        mult = 240;
    }
    return (room.base * mult) / 100;
}

}  // namespace app
