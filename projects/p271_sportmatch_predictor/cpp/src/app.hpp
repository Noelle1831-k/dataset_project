#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Team {
    std::string sport;
    long long w;
    long long d;
    long long l;
    long long gf;
    long long ga;
    Team();
};

struct Fixture {
    std::string home;
    std::string away;
    std::string sport;
    long long seq;
    bool has_pred;
    long long ph;
    long long pd;
    long long pa;
    std::string pick;
    bool evaluated;
    std::string actual;
    long long skill;
    Fixture();
};

struct Store {
    std::map<std::string, Team> teams;
    std::map<std::string, Fixture> fixtures;
    long long seq;
    Store();
};

struct HistoryEntry {
    std::string kind;
    std::string key;
    Team payload;
    bool has_payload;
    HistoryEntry();
};

struct Action {
    long long seq;
    std::string kind;
    std::string key;
    Action();
};

struct History {
    std::vector<HistoryEntry> stack;
    std::vector<Action> log;
    long long counter;
    History();
};

Team make_team(const std::string &sport, long long wins, long long draws, long long losses, long long gf, long long ga);
Fixture make_fixture(const std::string &home, const std::string &away, const std::string &sport, long long seq);
bool team_exists(const Store &store, const std::string &tid);
bool fixture_exists(const Store &store, const std::string &fid);
std::vector<std::string> team_ids(const Store &store);
std::vector<std::string> fixture_ids_sorted(const Store &store);
long long fixture_count(const Store &store);
Team snapshot_team(const Store &store, const std::string &tid);
void clear_prediction(Store &store, const std::string &fid);
void clear_evaluation(Store &store, const std::string &fid);

std::vector<std::string> tokenize(const std::string &line);
bool is_id(const std::string &tok);
bool parse_int(const std::string &tok, long long &out);
bool parse_nonneg(const std::string &tok, long long &out);
bool arg_count(const std::vector<std::string> &tokens, std::size_t want);
bool parse_status(const std::string &tok, std::string &out);

std::vector<std::string> cmd_team(const std::vector<std::string> &tokens, Store &store, History &hist);
std::vector<std::string> cmd_fixture(const std::vector<std::string> &tokens, Store &store, History &hist);
std::vector<std::string> cmd_predict(const std::vector<std::string> &tokens, Store &store, History &hist);
std::vector<std::string> cmd_eval(const std::vector<std::string> &tokens, Store &store, History &hist);

void record_action(History &hist, const std::string &kind, const std::string &key, const Team *payload);
bool undo_action(History &hist, Store &store, std::string &label, std::string &key);
std::vector<Action> recent_actions(const History &hist, long long limit);
std::string label_for(const std::string &kind);

long long max3(long long a, long long b, long long c);
long long form_points(const Store &store, const std::string &tid);
long long team_power(const Store &store, const std::string &tid, bool at_home);
void distribution(const Store &store, const std::string &fid, long long &p_home, long long &p_draw, long long &p_away);
std::string pick_outcome(long long p_home, long long p_draw, long long p_away);
long long skill_score(long long p_home, long long p_draw, long long p_away, const std::string &actual);
std::string stats_report(const Store &store);

std::vector<std::string> cmd_query(const std::vector<std::string> &tokens, Store &store, History &hist);
std::vector<std::string> cmd_rank(const std::vector<std::string> &tokens, Store &store, History &hist);

#endif
