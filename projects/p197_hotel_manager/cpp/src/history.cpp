#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

static const long long MAX_HISTORY = 400;

History::History() {
    this->frames.clear();
    this->dropped = 0;
}

void History::clear() {
    this->frames.clear();
    this->dropped = 0;
}

long long History::depth() const {
    return static_cast<long long>(this->frames.size());
}

string History::lastLabel() const {
    if (this->frames.empty()) {
        return "-";
    }
    return this->frames.back().label;
}

void History::record(HotelState &hotel, const string &label) {
    if (static_cast<long long>(this->frames.size()) >= MAX_HISTORY) {
        this->frames.erase(this->frames.begin());
        this->dropped += 1;
    }
    Frame frame;
    frame.label = label;
    frame.snap.capital = hotel.capital;
    frame.snap.revenue = hotel.revenue;
    frame.snap.guests = hotel.guests;
    frame.snap.nextBooking = hotel.nextBooking;
    frame.snap.rooms = hotel.rooms;
    frame.snap.bookings = hotel.bookings;
    frame.snap.staff = hotel.staff;
    this->frames.push_back(frame);
}

string History::undo(HotelState &hotel) {
    if (this->frames.empty()) {
        return "";
    }
    Frame frame = this->frames.back();
    this->frames.pop_back();
    hotel.capital = frame.snap.capital;
    hotel.revenue = frame.snap.revenue;
    hotel.guests = frame.snap.guests;
    hotel.nextBooking = frame.snap.nextBooking;
    hotel.rooms = frame.snap.rooms;
    hotel.bookings = frame.snap.bookings;
    hotel.staff = frame.snap.staff;
    return frame.label;
}

}  // namespace app
