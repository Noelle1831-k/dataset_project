#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_TOKEN = 24;
const long long MAX_MONEY = 1000000000LL;
const int MAX_TERRITORIES = 256;
const int MAX_HISTORY = 4096;

struct Territory {
    std::string id;
    std::string region;
    std::string segment;
    std::string product;
    long long quota;
    std::string rep;
    long long revenue;
    long long customers;

    Territory();
    Territory(const std::string &ident, const std::string &region_name,
              const std::string &segment_name, const std::string &product_name,
              long long quota_value);
    long long attainment() const;
    bool isAssigned() const;
    void touch(long long revenue_delta, long long customer_delta);
};

struct Store {
    std::map<std::string, Territory> items;

    int size() const;
    Territory *get(const std::string &ident);
    bool has(const std::string &ident) const;
    bool insert(const Territory &territory);
    bool erase(const std::string &ident);
    std::vector<Territory *> values();
};

struct Entry {
    std::string kind;
    std::string id;
    bool has_snapshot;
    Territory snapshot;
    std::string old_rep;
    long long old_quota;
    long long old_revenue;
    long long old_customers;
};

struct History {
    std::vector<Entry> entries;

    int depth() const;
    void push(const Entry &entry);
    bool pop(Entry &out);
    void clear();
};

struct Decoded {
    bool blank;
    std::string command;
    std::vector<std::string> args;
};

struct InputError {
    std::string code;
    explicit InputError(const std::string &value) : code(value) {}
};

std::vector<std::string> tokenize(const std::string &line);
bool isIdentifier(const std::string &value);
std::string requireIdentifier(const std::string &value);
long long parseInteger(const std::string &value, long long low, long long high);
void requireArity(const std::vector<std::string> &tokens, std::size_t count);
bool decodeCommand(const std::string &line, Decoded &out);

std::string add(Store &store, History &history, const std::vector<std::string> &args);
std::string assign(Store &store, History &history, const std::vector<std::string> &args);
std::string update(Store &store, History &history, const std::vector<std::string> &args);
std::string record(Store &store, History &history, const std::vector<std::string> &args);
std::string removeTerritory(Store &store, History &history, const std::vector<std::string> &args);
std::string undo(Store &store, History &history);

std::vector<Territory *> selectTerritories(Store &store, const std::string &region);
std::string formatRow(const Territory &territory);
std::vector<std::string> listQuery(Store &store, const std::vector<std::string> &args);

std::vector<Territory *> rankTerritories(Store &store, long long limit);
std::vector<std::string> rankQuery(Store &store, const std::vector<std::string> &args);

long long medianLower(std::vector<long long> values);
std::string bestRegion(Store &store);
std::vector<std::string> statsLines(Store &store);

std::vector<std::string> execute(Store &store, History &history,
                                 const std::string &command,
                                 const std::vector<std::string> &args);
std::vector<std::string> run(const std::vector<std::string> &lines);

#endif
