#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

const int MAX_DATASETS = 16;
const int MAX_TOKENS = 64;
const int MAX_ADD = 20;
const int MAX_HISTORY = 64;
const int MAX_K = 64;
const int ID_LEN = 12;
const int TOKEN_LEN = 16;

struct Dataset {
    std::string ds_id;
    std::vector<std::string> tokens;
    int total() const;
    std::map<std::string, int> token_counts() const;
};

struct Store {
    std::map<std::string, Dataset> data;
    Store();
    Dataset *get(const std::string &ds_id);
    int count() const;
    std::vector<std::string> sorted_ids() const;
    bool can_create() const;
    Dataset *create(const std::string &ds_id);
    void remove(const std::string &ds_id);
};

struct UndoRecord {
    std::string kind;
    std::string ds_id;
    bool existed;
    std::vector<std::string> tokens;
    UndoRecord(const std::string &record_kind, const std::string &id, bool had, const std::vector<std::string> &saved);
};

struct History {
    std::vector<UndoRecord> records;
    History();
    void record(const std::string &kind, const std::string &ds_id, bool existed, const std::vector<std::string> &tokens);
    int size() const;
    std::vector<std::string> undo(Store &store);
};

struct Summary {
    int total;
    int unique_count;
    std::string top;
    Summary(int count_total, int count_unique, const std::string &top_token);
};

bool is_alnum(char ch);
bool is_valid_id(const std::string &text);
bool is_valid_token(const std::string &text);
bool parse_uint(const std::string &text, long long *out);
std::string parse_metric(const std::string &text);
bool valid_tokens(const std::vector<std::string> &tokens);
std::vector<std::string> split_line(const std::string &line);

std::vector<std::string> do_add(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> do_del(Store &store, History &history, const std::vector<std::string> &args);
std::vector<std::string> do_merge(Store &store, History &history, const std::vector<std::string> &args);
bool replace_from_history(Store &store, const std::string &ds_id, bool existed, const std::vector<std::string> &tokens);

Summary summarize(const Dataset &dataset);
std::vector<std::string> do_get(Store &store, const std::vector<std::string> &args);
std::vector<std::string> do_list(Store &store, const std::vector<std::string> &args);

long long integer_sqrt(long long value);
int sim_score(const Dataset &left, const Dataset &right, const std::string &metric);
std::vector<std::string> build_stats(Store &store);

std::vector<std::string> nearest(Store &store, const std::string &ds_id, int limit, const std::string &metric);
std::vector<std::string> do_near(Store &store, const std::vector<std::string> &args);

#endif
