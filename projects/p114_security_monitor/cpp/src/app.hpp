#pragma once

#include <algorithm>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const std::size_t MAX_IDENT = 32;
const std::size_t MAX_EVENTS = 2048;
const std::size_t MAX_RULES = 512;
const std::size_t MAX_ALERTS = 8192;
const std::size_t MAX_HISTORY = 4096;

struct Event {
    std::string id;
    std::string src;
    std::string dst;
    long long port;
    long long bytes;
    bool deny;
};

struct Rule {
    std::string id;
    std::string pattern;
    int severity;
    long long threshold;
};

struct Alert {
    std::string id;
    std::string event_id;
    std::string rule_id;
    int severity;
    long long bytes;
    bool acked;
};

struct HistoryEntry {
    std::string kind;
    std::size_t index;
    bool created;
    Event old_event;
};

struct Engine {
    std::vector<Event> events;
    std::vector<Rule> rules;
    std::vector<Alert> alerts;
    std::vector<HistoryEntry> history;
    long long next_alert = 1;

    std::size_t find_event(const std::string &event_id) const;
    std::size_t find_rule(const std::string &rule_id) const;
    std::size_t find_alert(const std::string &alert_id) const;
    void remove_event(std::size_t index);
    void remove_rule(std::size_t index);
    bool event_capacity() const;
    bool rule_capacity() const;
    bool alert_capacity() const;
    bool history_capacity() const;
    void init();
};

std::vector<std::string> tokenize_line(const std::string &line);
bool parse_integer(const std::string &token, long long low, long long high,
                   long long &value);
bool parse_ident_token(const std::string &token, std::string &value);
bool parse_action_token(const std::string &token, bool &deny);

bool record_event_add(Engine &engine, std::size_t index);
bool record_event_update(Engine &engine, std::size_t index,
                         const Event &old_event);
bool record_rule_add(Engine &engine, std::size_t index);
bool record_scan(Engine &engine, std::size_t first_alert);
bool record_ack(Engine &engine, std::size_t index);
std::string undo_last(Engine &engine);

bool rule_matches(const Rule &rule, const Event &event);
void cmd_event(Engine &engine, const std::vector<std::string> &tokens,
               std::vector<std::string> &out);
void cmd_rule(Engine &engine, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);
void cmd_scan(Engine &engine, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);
void cmd_ack(Engine &engine, const std::vector<std::string> &tokens,
             std::vector<std::string> &out);

void cmd_list(Engine &engine, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);
void list_events(Engine &engine, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out);
void list_alerts(Engine &engine, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out);

struct RankRow {
    std::string src;
    long long bytes;
    long long denied;
    long long alerts;
    long long pending;
    long long severity;
    long long score;
};

std::vector<RankRow> aggregate_sources(const Engine &engine);
void rank_rows(std::vector<RankRow> &rows);
void cmd_rank(Engine &engine, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);

struct Stats {
    long long events;
    long long rules;
    long long alerts;
    long long pending;
    long long bytes;
    long long avg;
    long long median;
    long long deny;
};

Stats collect_stats(const Engine &engine);
std::string format_stats(const Stats &stats);
void cmd_stats(Engine &engine, const std::vector<std::string> &tokens,
               std::vector<std::string> &out);

bool dispatch(Engine &engine, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);
int run_stream(std::istream &input, std::ostream &output);
