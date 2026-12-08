#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <climits>
#include <utility>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Entry {
    std::string ident;
    i64 port = 0;
    std::string proto;
    std::string peer;
    std::string tier;
    i64 risk = 0;
    bool active = true;
    bool blocked() const;
    Entry clone() const;
};

namespace lex {
std::vector<std::string> tokenize(const std::string &line);
std::string normalize(const std::string &token);
bool parse_int(const std::string &token, i64 low, i64 high, i64 &out);
bool parse_rollback(const std::vector<std::string> &tokens, i64 &out);
bool parse_limit(const std::vector<std::string> &tokens, i64 &out, bool &has_value);
}

namespace dom {
bool valid_ident(const std::string &token);
bool valid_proto(const std::string &token);
bool valid_tier(const std::string &token);
bool valid_field(const std::string &token);
bool make_entry(const std::string &ident, i64 port, const std::string &proto,
                const std::string &peer, const std::string &tier, i64 risk, Entry &out);
bool update_entry(Entry &entry, const std::string &field, const std::string &raw);
}

class Registry {
public:
    bool contains(const std::string &ident) const;
    Entry *get(const std::string &ident);
    const Entry *get(const std::string &ident) const;
    bool add(const Entry &entry);
    bool remove(const std::string &ident);
    std::vector<Entry> all() const;
    std::vector<Entry> active() const;
    std::pair<i64, i64> counters() const;
    std::vector<Entry> snapshot() const;
    void restore(const std::vector<Entry> &state);
private:
    std::map<std::string, Entry> items_;
};

class Journal {
public:
    void record_state(const std::string &action, const std::vector<Entry> &state);
    i64 depth() const;
    std::vector<std::string> history() const;
    bool rollback(Registry &repository, i64 steps, i64 &applied);
private:
    std::deque<std::vector<Entry>> states_;
    std::deque<std::string> actions_;
};

namespace search {
bool filter_entries(const std::vector<Entry> &entries, const std::string &raw_field,
                    const std::string &op, const std::string &raw_value,
                    std::vector<Entry> &out);
std::vector<Entry> leaderboard(const std::vector<Entry> &entries, i64 limit);
}

namespace metrics {
struct Report {
    i64 count = 0, blocked = 0, mean = 0, median = 0, min = 0, max = 0, p90 = 0;
};
Report calculate(const std::vector<Entry> &entries);
std::string build_report(const std::vector<Entry> &entries);
}

class OperationEngine {
public:
    OperationEngine(Registry &repository, Journal &journal);
    bool handle(const std::string &command, const std::vector<std::string> &tokens,
                std::vector<std::string> &lines);
private:
    bool _register(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _update(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _remove(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _rollback(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _filter(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _leaderboard(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    bool _report(const std::vector<std::string> &tokens, std::vector<std::string> &lines);
    Registry &repo_;
    Journal &journal_;
};

std::string format_entry(const Entry &entry);
}
