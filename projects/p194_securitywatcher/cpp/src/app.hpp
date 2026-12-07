#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Tokens {
    std::string cmd;
    std::vector<std::string> args;
};

struct Item {
    std::string id;
    std::string kind;
    int risk;
    int obs;
    std::string status;
    std::string name;
};

struct Tally {
    int open_count;
    int quarantined_count;
    int removed_count;
};

struct Store {
    std::map<std::string, Item> items;
    Item *find(const std::string &id);
    void insert(const Item &item);
    bool erase(const std::string &id);
    std::vector<std::string> ordered_ids() const;
    std::vector<Item *> select(const std::string &status);
    std::vector<Item *> active();
    int size() const;
    Tally counts() const;
};

struct Record {
    std::string action;
    std::string id;
    int risk;
    int obs;
    std::string status;
    std::vector<std::pair<std::string, std::string> > touched;
};

struct History {
    std::vector<Record> records;
    void push(const Record &rec);
    std::string undo(Store &store);
};

Tokens tokenize(const std::string &line);
bool valid_id(const std::string &token);
bool valid_kind(const std::string &token);
bool valid_name(const std::string &token);
bool parse_int(const std::string &token, long long &out);
bool parse_bounded(const std::string &token, int low, int high, int &out);

std::vector<std::string> do_add(Store &store, History &history,
                                const std::vector<std::string> &args);
std::vector<std::string> do_observe(Store &store, History &history,
                                    const std::vector<std::string> &args);
std::vector<std::string> do_quarantine(Store &store, History &history,
                                       const std::vector<std::string> &args);
std::vector<std::string> do_purge(Store &store, History &history,
                                  const std::vector<std::string> &args);

std::vector<std::string> do_list(Store &store,
                                 const std::vector<std::string> &args);
std::vector<std::string> do_top(Store &store,
                                const std::vector<std::string> &args);
std::vector<std::string> do_health(Store &store,
                                   const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const Tokens &tokens);
std::vector<std::string> run(const std::vector<std::string> &lines);

#endif
