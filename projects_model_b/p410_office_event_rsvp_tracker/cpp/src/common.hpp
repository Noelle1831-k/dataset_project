#pragma once

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Full };

struct Event {
    std::string id;
    i64 capacity = 0;
    int seq = 0;
    std::map<std::string, std::string> guests;
};

struct Counts {
    i64 yes = 0;
    i64 no = 0;
    i64 wait = 0;
    i64 total = 0;
};

struct Mutation {
    Status status = Status::Ok;
    bool has_snapshot = false;
    Event snapshot;
};

struct Row {
    std::string id;
    i64 yes = 0;
    i64 fill_bp = 0;
};

struct Report {
    std::string event;
    i64 capacity = 0;
    i64 total = 0;
    i64 yes = 0;
    i64 no = 0;
    i64 wait = 0;
    i64 fill_bp = 0;
    i64 attendance_bp = 0;
};

struct ParsedLine {
    bool ok = false;
    std::vector<std::pair<std::string, std::string>> pairs;
};

class Registry {
public:
    Status create(const std::string& id, i64 capacity);
    Event* get(const std::string& id);
    const Event* get(const std::string& id) const;
    bool has(const std::string& id) const;
    void put(const Event& event);
    bool remove(const std::string& id);
    std::vector<Event> all() const;

private:
    std::unordered_map<std::string, Event> events_;
    int sequence_ = 0;
};

struct JournalEntry {
    std::string event_id;
    bool had_event = false;
    Event snapshot;
};

class JournalLog {
public:
    void record(const std::string& id, const std::optional<Event>& snapshot);
    void discard(const std::string& id);
    std::pair<Status, int> rollback(Registry& registry, const std::string& id, int steps);

private:
    std::vector<JournalEntry> entries_;
};

Event make_event(const std::string& id, i64 capacity, int sequence);
Counts reservation_counts(const Event& event);
i64 rate_bp(i64 numerator, i64 denominator);
bool confirmed_full(const Event& event);

std::vector<std::string> split_line(const std::string& line);
ParsedLine parse_pairs(const std::vector<std::string>& tokens);
std::optional<i64> parse_integer(const std::string& text, i64 lower, i64 upper);
bool valid_id(const std::string& text);
bool valid_status(const std::string& text);
bool require_keys(const ParsedLine& parsed, const std::vector<std::string>& allowed);

Mutation create_event(Registry& registry, const std::string& id, i64 capacity);
Mutation apply_rsvp(Registry& registry, const std::string& id, const std::string& guest,
                    const std::string& status);
Mutation cancel_rsvp(Registry& registry, const std::string& id, const std::string& guest);

std::pair<Status, std::vector<std::string>> filter_reservations(
    const Registry& registry, const std::string& id, const std::string& status);
std::vector<Row> leaderboard(const Registry& registry, std::size_t limit = 3);

Report event_report(const Event& event);
std::string format_report(const Report& report);
std::string format_rank(std::size_t position, const Row& row);

}  // namespace engine
