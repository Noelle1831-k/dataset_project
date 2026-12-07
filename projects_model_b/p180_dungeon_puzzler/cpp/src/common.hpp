#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 TIER_MIN = 1;
constexpr i64 TIER_MAX = 5;
constexpr i64 REWARD_MIN = 10;
constexpr i64 REWARD_MAX = 900;
constexpr i64 COST_MIN = 1;
constexpr i64 COST_MAX = 25;
constexpr i64 HINT_COST = 3;
constexpr i64 HINT_MAX = 5;
constexpr i64 PENALTY_STEP = 25;
constexpr i64 ROOM_LIMIT = 128;
constexpr i64 JOURNAL_CAP = 128;
constexpr i64 DEFAULT_MAXHP = 100;
constexpr i64 DEFAULT_FOCUS = 20;

constexpr const char *STATE_LOCKED = "LOCKED";
constexpr const char *STATE_OPEN = "OPEN";
constexpr const char *STATE_SOLVED = "SOLVED";

struct Args {
    std::vector<std::pair<std::string, std::string>> pairs;
    bool has(const std::string &key) const;
    std::string get(const std::string &key) const;
    i64 number(const std::string &key, i64 fallback) const;
};

struct Room {
    std::string id;
    i64 tier = 0;
    i64 reward = 0;
    i64 cost = 0;
    std::string state = STATE_LOCKED;
    i64 hints = 0;
    i64 payout = 0;
};

struct Snapshot {
    i64 maxhp = 0;
    i64 focusCap = 0;
    i64 hp = 0;
    i64 focus = 0;
    i64 score = 0;
    i64 turns = 0;
    std::map<std::string, Room> rooms;
};

class Repository {
public:
    std::map<std::string, Room> rooms;
    i64 maxhp = DEFAULT_MAXHP;
    i64 focusCap = DEFAULT_FOCUS;
    i64 hp = DEFAULT_MAXHP;
    i64 focus = DEFAULT_FOCUS;
    i64 score = 0;
    i64 turns = 0;
    bool initialized = false;

    void reset(i64 maxhpArg, i64 focusArg);
    bool isFull() const;
    bool add(const Room &room);
    Room *find(const std::string &rid);
    void counts(i64 &solved, i64 &openRooms, i64 &locked) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

class Journal {
public:
    std::deque<Snapshot> entries;
    void clear();
    void record(const Snapshot &snap);
    i64 available() const;
    const Snapshot *readBack(i64 steps) const;
    void discard(i64 steps);
};

struct Metrics {
    i64 count = 0;
    i64 meanX100 = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
};

std::string lex_trim(const std::string &text);
bool lex_parse(const std::string &line, std::string &cmd, Args &args, std::string &error);
std::string lex_validate(const std::string &cmd, const Args &args);
bool lex_int_value(const std::string &text, i64 &out);
bool lex_valid_id(const std::string &text);

bool dom_make_room(const std::string &rid, i64 tier, i64 reward, i64 cost, Room &out);
i64 dom_payout(i64 reward, i64 hints);
i64 dom_clamp(i64 value, i64 low, i64 high);

std::string ops_room(Repository &repo, Journal &journal, const Args &args);
std::string ops_enter(Repository &repo, Journal &journal, const Args &args);
std::string ops_hint(Repository &repo, Journal &journal, const Args &args);
std::string ops_solve(Repository &repo, Journal &journal, const Args &args);

std::string jrn_apply_rollback(Repository &repo, Journal &journal, i64 n);

bool srch_matches(const Room &room, const Args &args);
std::vector<Room> srch_select(const Repository &repo, const Args &args);

Metrics met_compute(const std::vector<i64> &values);
std::string met_render(const Metrics &metrics);
std::string met_row(const Room &room);
std::vector<std::string> met_filter(const std::vector<Room> &rooms);
std::vector<std::string> met_stats(const Repository &repo);

}  // namespace engine
