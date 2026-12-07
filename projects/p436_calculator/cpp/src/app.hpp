#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <utility>
#include <algorithm>

static const long long LIMIT = 1000000000LL;
static const int NAME_LIMIT = 16;
static const int MAX_POW = 12;

struct Store {
    std::map<std::string, long long> values;
    long long revision;
    Store();
    bool has(const std::string &name) const;
    bool get(const std::string &name, long long &out) const;
    bool put(const std::string &name, long long value);
    bool remove(const std::string &name);
    int count() const;
    std::vector<std::pair<std::string, long long> > items() const;
};

struct Entry {
    long long seq;
    std::string kind;
    std::string name;
    bool existed;
    long long prev;
    std::string text;
};

struct History {
    std::vector<Entry> entries;
    long long seq;
    History();
    Entry &record(const std::string &kind, const std::string &name, bool existed, long long previous);
    bool annotate(const std::string &text);
    int size() const;
    std::vector<Entry> tail(int limit) const;
    bool undo(Store &store, std::string &kind, std::string &name);
};

std::vector<std::string> tokenize(const std::string &line);
bool is_comment(const std::vector<std::string> &tokens);
bool is_name(const std::string &tok);
bool parse_integer(const std::string &tok, long long &out);
long long trunc_div(long long a, long long b);
std::string op_code(const std::string &tok);
bool parse_bound(const std::string &tok, long long low, long long high, long long &out);

std::string classify(const std::string &tok);
bool resolve_operand(Store &store, const std::string &tok, long long &value, std::string &status);
std::vector<Entry> history_window(const History &hist, int limit);
std::string entry_line(const Entry &entry);
std::vector<std::string> describe(const std::vector<Entry> &entries);

std::vector<std::string> cmd_set(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> cmd_del(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> cmd_calc(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> cmd_conv(Store &store, History &hist, const std::vector<std::string> &args);
long long apply_op(const std::string &op, long long a, long long b, std::string &err);

bool precedes(const std::pair<std::string, long long> &left, const std::pair<std::string, long long> &right);
void sort_ranked(std::vector<std::pair<std::string, long long> > &items);
std::vector<std::string> rank_lines(const std::vector<std::pair<std::string, long long> > &items, int k);

struct Stats {
    long long count;
    long long sum;
    long long min_value;
    long long max_value;
    long long mean;
    long long median;
};

long long median_of(std::vector<long long> values);
Stats summary(Store &store);
std::string format_stats(const Stats &stats);

#endif
