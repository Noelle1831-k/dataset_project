#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_ID_LEN = 16;
const int MAX_DIGITS = 15;
const int MAX_LEVELS = 64;
const int MAX_HINTS = 3;
const int MAX_UNDO = 100;
const int MAX_TOP = 50;
const int MAX_PUZZLE_LEN = 60;
const long long MOD_SEQ = 1000003LL;
const long long MOD_PROD = 1000000007LL;

struct Snapshot {
    bool solved;
    int attempts;
    int hints;
    long long score;
};

struct Level {
    std::string id;
    std::string gen;
    std::string op;
    int a;
    int b;
    int n;
    std::vector<long long> seq;
    long long answer;
    bool solved;
    int attempts;
    int hints;
    long long score;
    Level();
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    bool has_snap;
    Snapshot snap;
};

struct Store {
    std::map<std::string, Level> levels;
    std::vector<HistoryEntry> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &tok, long long &out);
bool parse_identifier(const std::string &tok, std::string &out);
bool parse_rule(const std::string &tok, const std::vector<std::string> &allowed, std::string &out);
std::vector<std::string> rule_names(const char *const *items, int count);
std::string upper_copy(const std::string &text);

std::vector<long long> build_sequence(const std::string &gen, int a, int b, int n);
long long compute_answer(const std::string &op, const std::vector<long long> &seq);
Level make_level(const std::string &id, const std::string &gen, const std::string &op,
                 int a, int b, int n);
Snapshot snapshot_of(const Level &level);
void restore_level(Level &level, const Snapshot &snap);

int store_count(const Store &store);
bool store_has(const Store &store, const std::string &id);
Level *store_get(Store &store, const std::string &id);
void store_add(Store &store, const Level &level);
void store_remove(Store &store, const std::string &id);
std::vector<std::string> store_ids(const Store &store);
std::vector<Level *> store_ordered(Store &store);
std::vector<Level *> store_solved(Store &store);
long long store_score_sum(const Store &store);
int store_hint_sum(const Store &store);
int store_attempt_sum(const Store &store);

std::vector<std::string> create_level(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> answer_level(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> request_hint(Store &store, const std::vector<std::string> &toks);

void history_push(Store &store, const std::string &kind, const std::string &id,
                  const Snapshot *snap);
std::size_t history_depth(const Store &store);
std::vector<std::string> history_undo(Store &store, const std::vector<std::string> &toks);

bool level_matches(const Level &level, const std::string &filt);
std::vector<std::string> show_level(Store &store, const std::vector<std::string> &toks);
std::vector<std::string> list_levels(Store &store, const std::vector<std::string> &toks);
bool rank_before(const Level *left, const Level *right);
std::vector<std::string> top_levels(Store &store, const std::vector<std::string> &toks);
long long best_score(Store &store);
std::vector<std::string> stats_report(Store &store, const std::vector<std::string> &toks);

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &toks);
int run_stream();

#endif
