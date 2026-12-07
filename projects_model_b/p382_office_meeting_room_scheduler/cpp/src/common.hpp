#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    NotFound,
    Exists,
    Conflict,
    Range,
    State,
    Unknown,
    Limit
};

constexpr i64 WEEK_MINUTES = 10080;
constexpr i64 MIN_DURATION = 15;
constexpr i64 MAX_DURATION = 480;
constexpr i64 MIN_CAPACITY = 1;
constexpr i64 MAX_CAPACITY = 50;
constexpr i64 MIN_FLOOR = 0;
constexpr i64 MAX_FLOOR = 50;
constexpr std::size_t MAX_ROOMS = 64;
constexpr std::size_t MAX_BOOKINGS = 512;
constexpr std::size_t MAX_HISTORY = 64;

struct Room {
    std::string roomId;
    i64 capacity = 0;
    i64 floor = 0;
};

struct Booking {
    std::string bookingId;
    std::string roomId;
    i64 start = 0;
    i64 duration = 0;
    std::string host;

    i64 end() const { return start + duration; }
};

struct ParsedLine {
    std::string command;
    std::unordered_map<std::string, std::string> args;
};

struct Snapshot {
    std::unordered_map<std::string, Room> rooms;
    std::unordered_map<std::string, Booking> bookings;
    i64 nextBooking = 1;
};

struct RoomMetrics {
    Room room;
    i64 count = 0;
    i64 minutes = 0;
    i64 utilBp = 0;
};

struct RankRow {
    std::string roomId;
    i64 minutes = 0;
    i64 utilBp = 0;
};

Status parseLine(const std::string &line, ParsedLine &parsed, bool &blank);
i64 decodeInt(const std::string &text, Status &status);
std::string decodeId(const std::string &text, std::size_t maximum, Status &status);
Status requireKeys(const ParsedLine &parsed, const std::vector<std::string> &required,
                   const std::vector<std::string> &optional);
const char *statusCode(Status status);

Status validateRoomFields(i64 capacity, i64 floor);
Status validateWindow(i64 start, i64 duration, bool hasSeats, i64 seats);
Status validateHost(const std::string &host);
Room makeRoom(const std::string &roomId, i64 capacity, i64 floor);
Booking makeBooking(const std::string &bookingId, const std::string &roomId,
                    i64 start, i64 duration, const std::string &host);
bool overlaps(i64 leftStart, i64 leftDuration, i64 rightStart, i64 rightDuration);

class Registry {
public:
    Status addRoom(const Room &room);
    Status getRoom(const std::string &roomId, Room &out) const;
    Status addBooking(const Booking &booking);
    Status getBooking(const std::string &bookingId, Booking &out) const;
    Status removeBooking(const std::string &bookingId, Booking &out);
    std::string nextBookingId() const;
    std::vector<std::string> roomIds() const;
    std::vector<Booking> bookingsFor(const std::string &roomId) const;
    bool isAvailable(const std::string &roomId, i64 start, i64 duration) const;
    i64 bookedMinutes(const std::string &roomId, i64 from, i64 to) const;
    i64 bookingCount(const std::string &roomId) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

private:
    std::unordered_map<std::string, Room> rooms_;
    std::unordered_map<std::string, Booking> bookings_;
    i64 nextBooking_ = 1;
};

class Journal {
public:
    void record(const Snapshot &snapshot);
    std::size_t depth() const { return snapshots_.size(); }
    Status rollback(i64 steps, Registry &registry, i64 &applied);

private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal)
        : registry_(registry), journal_(journal) {}

    Status addRoom(const ParsedLine &parsed, std::vector<std::string> &lines);
    Status book(const ParsedLine &parsed, std::vector<std::string> &lines);
    Status cancel(const ParsedLine &parsed, std::vector<std::string> &lines);
    Status rollback(const ParsedLine &parsed, std::vector<std::string> &lines);

private:
    Registry &registry_;
    Journal &journal_;
};

Status availableRooms(const Registry &registry, i64 start, i64 duration, i64 seats,
                      bool hasFloor, i64 floor, std::vector<Room> &out);
Status leaderboardRows(const Registry &registry, i64 limit, i64 from, i64 to,
                       std::vector<RankRow> &out);

i64 utilizationBp(i64 minutes, i64 windowMinutes);
Status roomMetrics(const Registry &registry, const std::string &roomId, RoomMetrics &out);
i64 averageMinutes(const Registry &registry);
std::string renderRoom(const RoomMetrics &metrics);
std::string renderFindRow(const Room &room);
std::string renderRank(i64 position, const RankRow &row);
std::string renderError(Status status);

} // namespace engine
