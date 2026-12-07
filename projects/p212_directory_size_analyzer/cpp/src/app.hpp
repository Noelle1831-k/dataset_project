#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const long long MAX_BYTES = 1000000000000LL;
const int MAX_DIRS = 512;
const int MAX_HISTORY = 64;
const int MAX_DEPTH = 32;
const int MAX_NAME = 32;
const int MAX_OWNER = 24;
const long long MAX_ID = 1000000000LL;

struct Dir {
    long long id;
    std::string name;
    long long size;
    std::string owner;
    int depth;

    Dir() : id(0), size(0), depth(0) {}
    Dir(long long did, const std::string &label, long long bytes, const std::string &who, int level)
        : id(did), name(label), size(bytes), owner(who), depth(level) {}
};

struct Store {
    std::vector<Dir> records;
};

struct HistoryEntry {
    std::string kind;
    long long id;
    long long before;
    std::string owner;
    std::vector<Dir> records;

    HistoryEntry() : id(0), before(0) {}
};

struct History {
    std::vector<HistoryEntry> entries;
    int limit;
    int dropped;

    History() : limit(MAX_HISTORY), dropped(0) {}
};

struct Stats {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long maximum;
    long long minimum;
    long long outliers;
    long long maxdepth;

    Stats() : count(0), total(0), mean(0), median(0), maximum(0), minimum(0), outliers(0), maxdepth(0) {}
};

struct Engine {
    Store store;
    History journal;
    std::vector<std::string> dispatch(const std::vector<std::string> &tokens);
    std::vector<std::string> do_add(const std::vector<std::string> &tokens);
    std::vector<std::string> do_update(const std::vector<std::string> &tokens);
    std::vector<std::string> do_delete(const std::vector<std::string> &tokens);
    std::vector<std::string> do_purge(const std::vector<std::string> &tokens);
    std::vector<std::string> do_query(const std::vector<std::string> &tokens);
    std::vector<std::string> do_top(const std::vector<std::string> &tokens);
};

std::vector<std::string> tokenize(const std::string &line);
bool is_canonical_uint(const std::string &text);
bool parse_unsigned(const std::string &text, long long limit, long long &out);
bool parse_id(const std::string &text, long long &out);
bool valid_word(const std::string &text, int limit);
bool parse_owner(const std::string &text);
bool parse_bounds(const std::string &low_text, const std::string &high_text, long long &low, long long &high);

bool store_has(const Store &store, long long id);
const Dir *store_find(const Store &store, long long id);
Dir *store_find_mut(Store &store, long long id);
bool store_is_full(const Store &store);
void store_insert(Store &store, const Dir &record);
bool store_drop(Store &store, long long id);
std::vector<Dir> store_snapshot(const Store &store);
std::vector<Dir> store_owner_index(const Store &store, const std::string &owner);

std::string apply_add(Store &store, History &journal, long long id, const std::string &name, long long size,
                      const std::string &owner, int depth);
std::string apply_update(Store &store, History &journal, long long id, long long size);
std::string apply_delete(Store &store, History &journal, long long id);
std::string apply_purge(Store &store, History &journal, const std::string &owner);

void history_push(History &journal, const HistoryEntry &entry);
const HistoryEntry *history_peek(const History &journal);
bool history_pop(History &journal, HistoryEntry &out);
std::string history_replay(Store &store, History &journal);

bool record_matches(const Dir &record, long long low, long long high, const std::string &owner);
std::vector<Dir> query_range(const Store &store, long long low, long long high, const std::string &owner);
std::vector<std::string> render_rows(const std::vector<Dir> &records);

bool rank_before(const Dir &left, const Dir &right);
std::vector<Dir> top_k(const Store &store, long long k);
std::vector<std::string> render_ranked(const std::vector<Dir> &records);

long long middle_value(std::vector<long long> sizes);
Stats compute_stats(const Store &store);
std::string format_stats(const Stats &values);

#endif
