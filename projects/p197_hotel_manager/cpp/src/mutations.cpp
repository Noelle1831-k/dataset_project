#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

namespace app {

static const long long MAX_ROOMS = 40;
static const long long MAX_BOOKINGS = 200;
static const long long MAX_STAFF = 20;

string doInit(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    long long rooms = 0;
    long long capital = 0;
    if (!parseIntRange(tokens[1], 0, MAX_ROOMS, rooms)) {
        return "ERR ARG";
    }
    if (!parseIntRange(tokens[2], 0, 1000000, capital)) {
        return "ERR ARG";
    }
    hotel.reset(rooms, capital);
    history.clear();
    return "OK init rooms=" + to_string(rooms) + " capital=" + to_string(capital);
}

string doAddroom(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    string klass = "";
    long long base = 0;
    bool classOk = parseClass(tokens[1], klass);
    bool baseOk = parseIntRange(tokens[2], 10, 500, base);
    if (!classOk) {
        return "ERR CLASS";
    }
    if (!baseOk) {
        return "ERR ARG";
    }
    if (static_cast<long long>(hotel.rooms.size()) >= MAX_ROOMS) {
        return "ERR LIMIT";
    }
    if (hotel.capital < 50) {
        return "ERR FUNDS";
    }
    string rid = nextRoomId(hotel.rooms.size());
    history.record(hotel, "ADDROOM " + rid);
    hotel.capital -= 50;
    Room room;
    room.id = rid;
    room.klass = klass;
    room.base = base;
    room.state = "FREE";
    room.booking = "";
    hotel.rooms.push_back(room);
    return "OK room " + rid + " " + klass + " " + to_string(base);
}

string doBook(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    long long nights = 0;
    string guest = "";
    bool nightsOk = parseIntRange(tokens[2], 1, 30, nights);
    bool guestOk = parseName(tokens[3], guest);
    if (!nightsOk || !guestOk) {
        return "ERR ARG";
    }
    Room *room = hotel.findRoom(tokens[1]);
    if (room == NULL) {
        return "ERR ROOM";
    }
    if (!room->booking.empty() || room->state == "OCC") {
        return "ERR BUSY";
    }
    if (static_cast<long long>(hotel.bookings.size()) >= MAX_BOOKINGS) {
        return "ERR LIMIT";
    }
    string bid = "B" + to_string(hotel.nextBooking);
    long long price = hotel.nightlyPrice(*room);
    history.record(hotel, "BOOK " + bid);
    hotel.nextBooking += 1;
    room->booking = bid;
    Booking booking;
    booking.id = bid;
    booking.room = tokens[1];
    booking.guest = guest;
    booking.nights = nights;
    booking.price = price;
    booking.rating = 0;
    booking.state = "PEND";
    hotel.bookings.push_back(booking);
    return "OK booking " + bid + " room " + tokens[1] + " price " + to_string(price);
}

string doCheckin(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    Booking *booking = hotel.findBooking(tokens[1]);
    if (booking == NULL) {
        return "ERR BOOKING";
    }
    if (booking->state != "PEND") {
        return "ERR STATE";
    }
    Room *room = hotel.findRoom(booking->room);
    if (room == NULL) {
        return "ERR ROOM";
    }
    history.record(hotel, "CHECKIN " + booking->id);
    booking->state = "OPEN";
    room->state = "OCC";
    hotel.guests += 1;
    return "OK checkin " + booking->id + " room " + booking->room;
}

string doCheckout(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    Booking *booking = hotel.findBooking(tokens[1]);
    long long rating = 0;
    bool ratingOk = parseIntRange(tokens[2], 1, 5, rating);
    if (booking == NULL) {
        return "ERR BOOKING";
    }
    if (!ratingOk) {
        return "ERR RATING";
    }
    if (booking->state != "OPEN") {
        return "ERR STATE";
    }
    Room *room = hotel.findRoom(booking->room);
    long long amount = booking->nights * booking->price;
    history.record(hotel, "CHECKOUT " + booking->id);
    booking->state = "CLOSED";
    booking->rating = rating;
    hotel.revenue += amount;
    if (room != NULL) {
        room->state = "FREE";
        room->booking = "";
    }
    return "OK checkout " + booking->id + " amount " + to_string(amount);
}

string doPrice(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    Room *room = hotel.findRoom(tokens[1]);
    long long base = 0;
    bool baseOk = parseIntRange(tokens[2], 10, 500, base);
    if (room == NULL) {
        return "ERR ROOM";
    }
    if (!baseOk) {
        return "ERR ARG";
    }
    history.record(hotel, "PRICE " + room->id);
    room->base = base;
    return "OK price " + room->id + " " + to_string(base);
}

string doStaff(HotelState &hotel, History &history, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    string name = "";
    long long wage = 0;
    bool nameOk = parseName(tokens[1], name);
    bool wageOk = parseIntRange(tokens[2], 10, 400, wage);
    if (!nameOk || !wageOk) {
        return "ERR ARG";
    }
    if (hotel.findStaff(name) != NULL) {
        return "ERR DUP";
    }
    if (static_cast<long long>(hotel.staff.size()) >= MAX_STAFF) {
        return "ERR LIMIT";
    }
    history.record(hotel, "STAFF " + name);
    Staff member;
    member.name = name;
    member.wage = wage;
    hotel.staff.push_back(member);
    hotel.capital -= wage;
    return "OK staff " + name + " " + to_string(wage);
}

}  // namespace app
