#ifndef HOTEL_COMMON_HPP
#define HOTEL_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Active = 1, Completed = 2, Cancelled = 3 };

struct Booking {
    std::string id;
    std::string kind;
    int nights = 0;
    int remaining = 0;
    int guests = 0;
    i64 rate = 0;
    Status status = Status::Active;
};

struct Registry {
    std::vector<Booking> records;
    Booking *find(const std::string &id);
    bool contains(const std::string &id);
    void append(const Booking &booking);
    std::vector<Booking *> active();
    int used_rooms(const std::string &kind);
    int status_count(Status status) const;
};

struct HotelState {
    bool initialized = false;
    i64 cash = 0;
    int rooms = 0;
    int staff = 0;
    int day = 0;
    i64 rating = 0;
    i64 revenue = 0;
    int completed = 0;
    int cancelled = 0;
    Registry registry;
};

class JournalLog {
public:
    void clear();
    void capture(const HotelState &state);
    bool rollback(int steps, HotelState &out);
    int size() const;
private:
    std::vector<HotelState> snapshots_;
};

struct LexLine {
    std::string command;
    std::map<std::string, std::string> fields;
};

bool lex_parse(const std::string &raw, LexLine &line);
i64 lex_int(const std::string &raw, i64 low, i64 high, const char *name);
std::string lex_id(const std::string &raw);
std::vector<std::string> lex_fields(
    const LexLine &line, std::initializer_list<const char *> required);
void lex_no_fields(const LexLine &line);

i64 clamp_rating(i64 value);
int room_capacity(const std::string &kind);
std::unordered_map<std::string, int> room_inventory(int rooms);
Booking domain_build(const std::string &id, const std::string &kind,
                     int nights, int guests, i64 rate);

i64 used_rooms(HotelState &state, const std::string &kind);
std::vector<Booking *> ranked_active(Registry &registry);
std::vector<i64> active_rates(Registry &registry);
std::string top_booking(Registry &registry);

i64 mean_rate(const std::vector<i64> &rates);
i64 median_rate(std::vector<i64> rates);
std::string metrics_report(HotelState &state);

class OperationEngine {
public:
    HotelState state;
    JournalLog journal;
    OperationEngine();
    std::string initialize(const LexLine &line);
    std::string book(const LexLine &line);
    std::string modify(const LexLine &line);
    std::string cancel(const LexLine &line);
    std::string advance(const LexLine &line);
    std::string rollback(const LexLine &line);
};

}  // namespace engine

#endif
