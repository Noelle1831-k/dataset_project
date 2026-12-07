#ifndef P206_CHORD_COMMON_HPP
#define P206_CHORD_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, NoHistory, Syntax };

struct Event {
    i64 id;
    std::string chord;
    std::string quality;
    i64 beats;
    i64 velocity;
};

struct Result {
    Status status;
    std::vector<std::string> lines;
};

struct ParsedLine {
    bool is_empty;
    Status status;
    std::string command;
    Args args;
};

struct EventResult {
    Status status;
    std::optional<Event> event;
};

using Snapshot = std::map<i64, Event>;

inline std::string status_text(Status status) {
    switch (status) {
    case Status::BadArg: return "ERR ARG";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Empty: return "ERR EMPTY";
    case Status::Exists: return "ERR EXISTS";
    case Status::NoHistory: return "ERR NO_HISTORY";
    case Status::Syntax: return "ERR SYNTAX";
    default: return "OK";
    }
}

inline Result fail(Status status) {
    return Result{status, std::vector<std::string>{status_text(status)}};
}

ParsedLine lex_decode(const std::string &raw);
bool lex_parse_int(const std::string &text, i64 low, i64 high, i64 &out);

bool dom_token(const std::string &field, const std::string &value, std::string &out);
bool dom_number(const std::string &field, const std::string &text, i64 &out);
EventResult dom_build(const Args &args);
EventResult dom_patch(const Event &base, const Args &patch);
std::string dom_fields(const Event &event);
std::string dom_render(const Event &event);

class Registry {
public:
    bool contains(i64 event_id) const;
    std::optional<Event> get(i64 event_id) const;
    void add(const Event &event);
    void replace(const Event &event);
    std::optional<Event> remove(i64 event_id);
    std::vector<Event> ordered() const;
    std::size_t count() const;
    i64 total_beats() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

private:
    std::map<i64, Event> events_;
};

class JournalLog {
public:
    void record(const Snapshot &snapshot);
    std::size_t available() const;
    Result rollback(Registry &registry, i64 steps);

private:
    std::deque<Snapshot> history_;
};

class OperationEngine {
public:
    Result add(const Args &args);
    Result update(const Args &args);
    Result remove(const Args &args);
    Result inspect(const Args &args);
    Result rollback(const Args &args);
    const Registry &registry() const { return registry_; }

private:
    Registry registry_;
    JournalLog journal_;
};

Result srch_filter(const std::vector<Event> &events, const Args &args);
Result met_report(const std::vector<Event> &events);

}  // namespace engine

#endif
