#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

const int ID_MIN = 1;
const int ID_MAX = 999999;
const int AMOUNT_MIN = 100;
const int AMOUNT_MAX = 100000000;
const int UNITS_MIN = 1;
const int UNITS_MAX = 1000000;
const std::size_t WORD_MIN = 1;
const std::size_t WORD_MAX = 16;
const std::size_t REGION_MAX = 12;
const int LIMIT_MIN = 1;
const int LIMIT_MAX = 1000;
const int MAX_RECORDS = 512;
const int MAX_HISTORY = 4096;

struct AppError {
    std::string code;
    explicit AppError(const std::string &value) : code(value) {}
};

struct Record {
    int id;
    std::string rep;
    std::string region;
    int amount;
    int units;
};

struct Store {
    std::map<int, Record> records;
    int peak_size;
};

struct Action {
    std::string op;
    int id;
    int amount;
    int units;
    Record rec;
};

struct History {
    std::vector<Action> actions;
    int replays;
};

struct RepRow {
    std::string rep;
    long long total;
    long long units;
    int count;
};

struct Stats {
    int count;
    long long total;
    long long mean;
    int median;
    int max_value;
    int min_value;
    long long units;
    int reps;
};

void fail(const std::string &code);
std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &token, int lo, int hi);
int parse_id(const std::string &token);
int parse_amount(const std::string &token);
int parse_units(const std::string &token);
int parse_limit(const std::string &token);
bool valid_word(const std::string &token, std::size_t max_len);
std::string parse_name(const std::string &token);
std::string parse_region(const std::string &token);
void expect_argc(const std::vector<std::string> &tokens, std::size_t expected);
std::size_t expect_range(const std::vector<std::string> &tokens, std::size_t low, std::size_t high);

Record make_record(int rid, const std::string &rep, const std::string &region, int amount, int units);
void store_init(Store &store);
bool has_record(Store &store, int id);
Record *find_record(Store &store, int id);
Record require_record(Store &store, int id);
bool insert_record(Store &store, const Record &rec);
bool remove_record(Store &store, int id, Record *out);
bool replace_record(Store &store, int id, int amount, int units);
std::vector<int> sorted_ids(Store &store);

void history_init(History &history);
void history_record(History &history, const Action &action);
bool history_pop(History &history, Action *out);
std::string apply_inverse(Store &store, const Action &action);

void apply_add(Store &store, History &history, const std::vector<std::string> &tokens,
               std::vector<std::string> &out);
void apply_update(Store &store, History &history, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out);
void apply_delete(Store &store, History &history, const std::vector<std::string> &tokens,
                  std::vector<std::string> &out);
void apply_undo(Store &store, History &history, std::vector<std::string> &out);

std::string format_record(const Record &rec);
void query_get(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out);
bool record_matches(const Record &rec, bool has_region, const std::string &region,
                    bool has_range, int low, int high);
void query_list(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out);

std::vector<RepRow> aggregate_reps(Store &store, bool has_region, const std::string &region);
void rank_rows(std::vector<RepRow> &rows);
std::vector<RepRow> top_k(std::vector<RepRow> &rows, int k);
void apply_rank(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out);

long long integer_mean(long long total, int count);
int lower_median(const std::vector<int> &sorted_amounts, int count);
Stats compute_stats(Store &store, bool has_region, const std::string &region);
std::string render_stats(const Stats &stats);
void apply_stats(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out);

void dispatch(Store &store, History &history, const std::vector<std::string> &tokens,
              std::vector<std::string> &out);
int run(std::istream &stream);

#endif
