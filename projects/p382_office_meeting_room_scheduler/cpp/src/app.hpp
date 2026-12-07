#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

struct Room {
    long long room_id;
    long long capacity;
    long long rate;
};

struct Booking {
    long long booking_id;
    long long room_id;
    long long start;
    long long end;
    long long attendees;
    long long price;

    long long duration() const;
    bool overlaps(long long other_start, long long other_end) const;
};

class Store {
public:
    std::map<long long, Room> rooms;
    std::map<long long, Booking> bookings;

    Room *room(long long room_id);
    Booking *booking(long long booking_id);
    void put_room(const Room &room);
    void put_booking(const Booking &booking);
    bool remove_booking(long long booking_id);
    std::vector<Booking> room_bookings(long long room_id) const;
    std::vector<Booking> active_bookings() const;
    long long room_count() const;
    long long booking_count() const;
};

struct Snapshot {
    Store state;
    std::string action;
};

class History {
public:
    explicit History(long long limit);
    void record(const Store &store, const std::string &action);
    void discard();
    std::string undo(Store &store);
    long long depth() const;

private:
    long long limit_;
    std::vector<Snapshot> snapshots_;
};

struct MutationResult {
    std::string error;
    std::string action;
    std::string line;
};

bool parse_uint(const std::string &token, long long &value);
std::vector<std::string> tokenize(const std::string &line);
std::string command_of(const std::vector<std::string> &tokens);
bool parse_uint_args(const std::vector<std::string> &tokens, size_t count,
                     std::vector<long long> &values, size_t offset = 1);

std::string validate_interval(long long start, long long end);
long long price_for(long long rate, long long duration);
long long overlapping_booking(const Store &store, long long room_id,
                              long long start, long long end,
                              long long ignore_id = -1);
MutationResult room_command(Store &store, long long room_id, long long capacity,
                            long long rate);
MutationResult book_command(Store &store, long long booking_id, long long room_id,
                            long long start, long long end, long long attendees);
MutationResult cancel_command(Store &store, long long booking_id);
MutationResult move_command(Store &store, long long booking_id, long long room_id,
                            long long start, long long end);

struct UsageRow {
    long long minutes;
    long long revenue;
    long long bookings;
};

struct RankRow {
    long long room_id;
    long long minutes;
    long long revenue;
    long long bookings;
};

UsageRow room_usage(const Store &store, long long room_id);
std::vector<Booking> query_bookings(const Store &store, long long room_id,
                                    long long start, long long end);
std::vector<std::string> format_query(const std::vector<Booking> &rows);

std::vector<RankRow> ranked_rooms(const Store &store, long long limit);
std::vector<std::string> format_rank(const std::vector<RankRow> &rows);

struct StatsRow {
    long long rooms;
    long long bookings;
    long long minutes;
    long long revenue;
    long long average;
    long long median;
    long long busiest;
    long long utilization;
};

StatsRow collect_stats(const Store &store);
std::string format_stats(const StatsRow &stats);

#endif
