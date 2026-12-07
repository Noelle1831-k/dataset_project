#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Range, State, Syntax, Command };

struct Ticket {
    std::string ticket_id;
    std::string agent;
    int priority = 1;
    std::string category;
    std::string status = "OPEN";
    int updates = 0;
};

struct Command {
    std::string name;
    std::unordered_map<std::string, std::string> pairs;
    std::string error;
    bool ok = false;
};

struct JournalEntry {
    std::string action;
    std::string ticket_id;
    bool has_before = false;
    Ticket before;
};

struct RankRow {
    std::string agent;
    i64 tickets = 0;
    i64 score = 0;
    i64 resolved = 0;
    i64 escalated = 0;
};

class Registry {
public:
    void add(const Ticket& ticket);
    void put(const Ticket& ticket);
    bool has(const std::string& ticket_id) const;
    const Ticket* find(const std::string& ticket_id) const;
    Ticket* find_mut(const std::string& ticket_id);
    bool erase(const std::string& ticket_id);
    std::vector<Ticket> all() const;
    size_t count() const;
    i64 revision() const;
private:
    std::unordered_map<std::string, Ticket> items_;
    i64 revision_ = 0;
};

class Journal {
public:
    void record(const std::string& action, const std::string& ticket_id, const Ticket* before);
    size_t size() const;
    bool can_rewind(i64 steps) const;
    std::vector<JournalEntry> rewind(i64 steps);
    std::string last_action() const;
private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> register_ticket(const std::unordered_map<std::string, std::string>& pairs);
    std::vector<std::string> update_ticket(const std::unordered_map<std::string, std::string>& pairs);
    std::vector<std::string> remove_ticket(const std::unordered_map<std::string, std::string>& pairs);
    std::vector<std::string> rollback(const std::unordered_map<std::string, std::string>& pairs);
    std::vector<std::string> inspect(const std::unordered_map<std::string, std::string>& pairs);
private:
    Registry& registry_;
    Journal& journal_;
};

Command lex_parse(const std::string& line);
bool lex_exact(const std::unordered_map<std::string, std::string>& pairs,
               std::initializer_list<const char*> names);
bool lex_id(const std::string& raw);
bool lex_agent(const std::string& raw);
bool lex_priority(const std::string& raw, int& value);
bool lex_category(const std::string& raw);
bool lex_status(const std::string& raw);
bool lex_int(const std::string& raw, i64& value);

Ticket dom_make(const std::string& ticket_id, const std::string& agent, int priority,
                const std::string& category);
i64 dom_score(const Ticket& ticket);
int dom_threshold(const Ticket& ticket);
bool dom_should_escalate(const Ticket& ticket);
bool dom_status_allowed(const std::string& current, const std::string& target);
Ticket dom_copy(const Ticket& ticket);

std::vector<std::string> ops_fail(Status status);
std::vector<std::string> search_filter(const Registry& registry,
    const std::unordered_map<std::string, std::string>& pairs);
std::vector<std::string> search_leaderboard(const Registry& registry,
    const std::unordered_map<std::string, std::string>& pairs);
i64 met_mean(const std::vector<i64>& values);
i64 met_median(const std::vector<i64>& values);
std::string met_ticket(const Ticket& ticket);
std::string met_inspect(const Ticket& ticket, int threshold);
std::vector<std::string> met_filter(const std::vector<Ticket>& tickets, i64 limit);
std::vector<std::string> met_leaderboard(const std::vector<RankRow>& rows, i64 limit);
}
