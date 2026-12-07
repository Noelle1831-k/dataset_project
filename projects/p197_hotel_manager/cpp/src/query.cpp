#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

string roomLine(const Room &room) {
    string state = "free";
    if (room.state == "OCC") {
        state = "occupied";
    }
    return "ROOM " + room.id + " " + room.klass + " " + to_string(room.base) + " " + state;
}

string bookingLine(const Booking &booking) {
    string state = "pending";
    if (booking.state == "OPEN") {
        state = "open";
    } else if (booking.state == "CLOSED") {
        state = "closed";
    }
    return "BOOKING " + booking.id + " " + booking.room + " " + to_string(booking.nights) +
           " " + booking.guest + " " + state + " " + to_string(booking.rating);
}

string staffLine(const Staff &member) {
    return "STAFF " + member.name + " " + to_string(member.wage);
}

vector<string> listRooms(const HotelState &hotel) {
    vector<string> lines;
    lines.push_back("ROOMS " + to_string(hotel.rooms.size()));
    for (size_t i = 0; i < hotel.rooms.size(); ++i) {
        lines.push_back(roomLine(hotel.rooms[i]));
    }
    return lines;
}

vector<string> listBookings(const HotelState &hotel) {
    vector<string> lines;
    lines.push_back("BOOKINGS " + to_string(hotel.bookings.size()));
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        lines.push_back(bookingLine(hotel.bookings[i]));
    }
    return lines;
}

vector<string> listStaff(const HotelState &hotel) {
    vector<string> lines;
    lines.push_back("STAFFS " + to_string(hotel.staff.size()));
    for (size_t i = 0; i < hotel.staff.size(); ++i) {
        lines.push_back(staffLine(hotel.staff[i]));
    }
    return lines;
}

vector<const Room *> filterRooms(const HotelState &hotel, const string &state) {
    vector<const Room *> picked;
    for (size_t i = 0; i < hotel.rooms.size(); ++i) {
        if (hotel.rooms[i].state == state) {
            picked.push_back(&hotel.rooms[i]);
        }
    }
    return picked;
}

vector<const Booking *> activeBookings(const HotelState &hotel) {
    vector<const Booking *> busy;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        if (hotel.bookings[i].state == "OPEN") {
            busy.push_back(&hotel.bookings[i]);
        }
    }
    for (size_t i = 1; i < busy.size(); ++i) {
        const Booking *key = busy[i];
        size_t j = i;
        while (j > 0 && busy[j - 1]->id > key->id) {
            busy[j] = busy[j - 1];
            j -= 1;
        }
        busy[j] = key;
    }
    return busy;
}

long long openBookingCount(const HotelState &hotel) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        if (hotel.bookings[i].state == "OPEN") {
            total += 1;
        }
    }
    return total;
}

long long pendingBookingCount(const HotelState &hotel) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        if (hotel.bookings[i].state == "PEND") {
            total += 1;
        }
    }
    return total;
}

long long closedBookingCount(const HotelState &hotel) {
    long long total = 0;
    for (size_t i = 0; i < hotel.bookings.size(); ++i) {
        if (hotel.bookings[i].state == "CLOSED") {
            total += 1;
        }
    }
    return total;
}

vector<string> doQuery(HotelState &hotel, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() == 2 && tokens[1] == "rooms") {
        return listRooms(hotel);
    }
    if (tokens.size() == 2 && tokens[1] == "bookings") {
        return listBookings(hotel);
    }
    if (tokens.size() == 2 && tokens[1] == "staff") {
        return listStaff(hotel);
    }
    if (tokens.size() == 2 && tokens[1] == "occupied") {
        vector<const Room *> taken = filterRooms(hotel, "OCC");
        lines.push_back("OCCUPIED " + to_string(taken.size()));
        for (size_t i = 0; i < taken.size(); ++i) {
            lines.push_back(roomLine(*taken[i]));
        }
        return lines;
    }
    if (tokens.size() == 2 && tokens[1] == "active") {
        vector<const Booking *> busy = activeBookings(hotel);
        lines.push_back("ACTIVE " + to_string(busy.size()));
        for (size_t i = 0; i < busy.size(); ++i) {
            lines.push_back(bookingLine(*busy[i]));
        }
        return lines;
    }
    if (tokens.size() == 3 && tokens[1] == "room") {
        Room *room = hotel.findRoom(tokens[2]);
        if (room == NULL) {
            lines.push_back("ERR ROOM");
            return lines;
        }
        lines.push_back(roomLine(*room));
        return lines;
    }
    if (tokens.size() == 3 && tokens[1] == "booking") {
        Booking *booking = hotel.findBooking(tokens[2]);
        if (booking == NULL) {
            lines.push_back("ERR BOOKING");
            return lines;
        }
        lines.push_back(bookingLine(*booking));
        return lines;
    }
    if (tokens.size() == 3 && tokens[1] == "staff") {
        Staff *member = hotel.findStaff(tokens[2]);
        if (member == NULL) {
            lines.push_back("ERR STAFF");
            return lines;
        }
        lines.push_back(staffLine(*member));
        return lines;
    }
    lines.push_back("ERR ARG");
    return lines;
}

}  // namespace app
