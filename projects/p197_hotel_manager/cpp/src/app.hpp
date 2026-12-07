#ifndef P197_APP_HPP
#define P197_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace app {

struct Room {
    std::string id;
    std::string klass;
    long long base;
    std::string state;
    std::string booking;
};

struct Booking {
    std::string id;
    std::string room;
    std::string guest;
    long long nights;
    long long price;
    long long rating;
    std::string state;
};

struct Staff {
    std::string name;
    long long wage;
};

struct HotelState {
    long long capital;
    long long revenue;
    long long guests;
    long long nextBooking;
    std::vector<Room> rooms;
    std::vector<Booking> bookings;
    std::vector<Staff> staff;

    HotelState();
    void reset(long long roomCount, long long startCapital);
    Room *findRoom(const std::string &rid);
    Booking *findBooking(const std::string &bid);
    Staff *findStaff(const std::string &name);
    long long occupiedCount() const;
    long long nightlyPrice(const Room &room) const;
    long long freeRoomCount() const;
};

struct Snapshot {
    long long capital;
    long long revenue;
    long long guests;
    long long nextBooking;
    std::vector<Room> rooms;
    std::vector<Booking> bookings;
    std::vector<Staff> staff;
};

struct Frame {
    std::string label;
    Snapshot snap;
};

struct History {
    std::vector<Frame> frames;
    long long dropped;

    History();
    void clear();
    long long depth() const;
    std::string lastLabel() const;
    void record(HotelState &hotel, const std::string &label);
    std::string undo(HotelState &hotel);
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseUint(const std::string &text, long long &out);
bool parseIntRange(const std::string &text, long long low, long long high, long long &out);
bool parseClass(const std::string &text, std::string &out);
bool parseName(const std::string &text, std::string &out);
std::string nextRoomId(std::size_t roomCount);

/* mutations.cpp */
std::string doInit(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doAddroom(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doBook(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doCheckin(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doCheckout(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doPrice(HotelState &hotel, History &history, const std::vector<std::string> &tokens);
std::string doStaff(HotelState &hotel, History &history, const std::vector<std::string> &tokens);

/* query.cpp */
std::string roomLine(const Room &room);
std::string bookingLine(const Booking &booking);
std::string staffLine(const Staff &member);
std::vector<std::string> listRooms(const HotelState &hotel);
std::vector<std::string> listBookings(const HotelState &hotel);
std::vector<std::string> listStaff(const HotelState &hotel);
std::vector<const Room *> filterRooms(const HotelState &hotel, const std::string &state);
std::vector<const Booking *> activeBookings(const HotelState &hotel);
long long openBookingCount(const HotelState &hotel);
long long pendingBookingCount(const HotelState &hotel);
long long closedBookingCount(const HotelState &hotel);
std::vector<std::string> doQuery(HotelState &hotel, const std::vector<std::string> &tokens);

/* ranking.cpp */
long long roomRevenue(const HotelState &hotel, const Room &room);
long long roomNights(const HotelState &hotel, const Room &room);
long long roomRating(const HotelState &hotel, const Room &room);
long long roomNumber(const std::string &rid);
std::vector<std::string> doRank(HotelState &hotel, const std::vector<std::string> &tokens);

/* analytics.cpp */
long long totalWages(const HotelState &hotel);
long long averageRatingX100(const HotelState &hotel);
long long medianRatingX100(const HotelState &hotel);
long long occupancyPct(const HotelState &hotel);
long long totalNights(const HotelState &hotel);
std::vector<std::string> doStats(HotelState &hotel);
std::vector<std::string> doState(HotelState &hotel, History &history);

/* main.cpp */
std::vector<std::string> handleCommand(HotelState &hotel, History &history, const std::vector<std::string> &tokens);

}  // namespace app

#endif
