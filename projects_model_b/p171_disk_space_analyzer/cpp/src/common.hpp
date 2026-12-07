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
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 MAX_SIZE = 1000000000000000LL;
constexpr i64 ALERT_BYTES = 1000000LL;
constexpr int MAX_ENTRIES = 2048;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Entry {
    std::string path;
    i64 size = 0;
    std::string kind;
};

struct Change {
    bool existed = false;
    Entry prior;
};

struct Registry {
    std::unordered_map<std::string, Entry> items;
};

struct Journal {
    std::deque<Change> changes;
};

struct Summary {
    i64 entries = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    std::string largest = "-";
};

std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_size(const std::string &token, i64 &value);
bool lex_kind(const std::string &token, std::string &kind);
bool lex_path(const std::string &token);

bool dom_build(const std::string &path, i64 size, const std::string &kind, Entry &out);
bool dom_alert(const Entry &entry);

bool reg_put(Registry &registry, const Entry &entry);
const Entry *reg_get(const Registry &registry, const std::string &path);
bool reg_remove(Registry &registry, const std::string &path);
i64 reg_total(const Registry &registry);

void jrn_record(Journal &journal, const Entry &prior, bool existed);
int jrn_replay(Registry &registry, Journal &journal, i64 steps);
std::size_t jrn_depth(const Journal &journal);

std::vector<std::string> ops_add(Registry &registry, Journal &journal,
                                 const std::string &path, i64 size, const std::string &kind);
std::vector<std::string> ops_update(Registry &registry, Journal &journal,
                                    const std::string &path, i64 size);
std::string ops_remove(Registry &registry, Journal &journal, const std::string &path);
std::string ops_rollback(Registry &registry, Journal &journal, i64 steps);

std::vector<Entry> srch_filter(const Registry &registry, const std::string &kind, i64 minimum);
std::vector<Entry> srch_top(const Registry &registry, i64 limit);

Summary met_summary(const std::vector<Entry> &entries);
std::string met_report(const Summary &summary);
std::vector<std::string> met_items(const std::string &title, const std::vector<Entry> &entries);

std::vector<std::string> route(Registry &registry, Journal &journal,
                               const std::vector<std::string> &tokens, bool &stop);
int main_run();
}
