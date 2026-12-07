#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

const long long LIMIT = 1000000000;
const int MAX_NAME = 31;
const int MAX_VARS = 256;
const int MAX_HISTORY = 1024;

class Store {
public:
    int size() const;
    bool contains(const std::string &name) const;
    bool get(const std::string &name, long long &value) const;
    bool set(const std::string &name, long long value);
    bool remove(const std::string &name);
    std::vector<std::pair<std::string, long long>> values() const;
    std::vector<std::string> names() const;
    long long total() const;
    long long minimum() const;
    long long maximum() const;
private:
    std::map<std::string, long long> variables;
};

class History {
public:
    void record_set(const Store &store, const std::string &name);
    void record_delete(const Store &store, const std::string &name);
    int depth() const;
    bool undo(Store &store);
private:
    struct Entry {
        std::string kind;
        std::string name;
        bool old_exists;
        long long old_value;
    };
    std::vector<Entry> entries;
};

long long checked(long long value);
long long trunc_div(long long a, long long b);
long long trunc_mod(long long a, long long b);
long long safe_add(long long a, long long b);
long long safe_sub(long long a, long long b);
long long safe_mul(long long a, long long b);
long long safe_pow(long long base, long long exponent);
long long sin_milli(long long degrees);

bool evaluate_expression(const std::string &text, const Store &store, long long &out, std::string &error);
void split_command(const std::string &line, std::string &command, std::string &rest);
bool split_first(const std::string &text, std::string &token, std::string &rest);
bool valid_name(const std::string &name);
int parse_count(const std::string &text);

std::string cmd_set(Store &store, History &history, const std::string &name, const std::string &expression);
std::string cmd_delete(Store &store, History &history, const std::string &name);
std::string cmd_eval(Store &store, const std::string &expression);
bool query_value(const Store &store, const std::string &name, long long &value);
std::string cmd_get(Store &store, const std::string &name);
int query_count(const Store &store);
std::vector<std::pair<std::string, long long>> ranked_pairs(const Store &store, std::size_t limit);
std::string cmd_top(const Store &store, int limit);
std::string cmd_stats(const Store &store);
std::string handle_command(const std::string &command, const std::string &rest, Store &store, History &history);

#endif
