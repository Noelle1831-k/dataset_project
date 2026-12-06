#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Rec {
    std::string fid;
    std::string name;
    std::string cls;
    int score;
    int size;
    int flags;
    bool quarantined;
};

struct Store {
    std::map<std::string, Rec> items;
};

struct Entry {
    std::string kind;
    std::string id;
    Rec snap;
};

struct History {
    std::vector<Entry> entries;
};

const int STORE_CAPACITY = 1000;
const int HISTORY_LIMIT = 250;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int low, int high, int &out);
std::string parse_id(const std::string &token);
std::string parse_name(const std::string &token);
std::string parse_class(const std::string &token);
bool parse_flags(const std::string &token, int &out);
int class_weight(const std::string &cls);
std::vector<std::string> error_line(const std::string &code);
bool arity(const std::vector<std::string> &tokens, std::size_t expected);

Rec make_record(const std::string &fid, const std::string &name, int score,
                int size, const std::string &cls, int flags);
bool has_record(const Store &st, const std::string &fid);
Rec *find_record(Store &st, const std::string &fid);
void insert_record(Store &st, const Rec &rec);
bool erase_record(Store &st, const std::string &fid);
int record_count(const Store &st);
bool at_capacity(const Store &st);
std::vector<Rec> all_records(const Store &st);
std::vector<std::string> sorted_ids(const Store &st);
std::vector<int> all_scores(const Store &st);

void push_entry(History &hist, const Entry &entry);
bool pop_entry(History &hist, Entry &out);
std::vector<std::string> apply_undo(Store &st, History &hist);

int popcount_bits(int value);
int threat_of(const Rec &rec);
std::string verdict_of(int threat);
std::string action_of(int threat);

std::vector<std::string> cmd_add(const std::vector<std::string> &tokens,
                                 Store &st, History &hist);
std::vector<std::string> cmd_update(const std::vector<std::string> &tokens,
                                    Store &st, History &hist);
std::vector<std::string> cmd_remove(const std::vector<std::string> &tokens,
                                    Store &st, History &hist);
std::vector<std::string> cmd_quarantine(const std::vector<std::string> &tokens,
                                        Store &st, History &hist);
std::vector<std::string> cmd_scan(const std::vector<std::string> &tokens,
                                  const Store &st);
std::vector<std::string> cmd_list(const std::vector<std::string> &tokens,
                                  const Store &st);
std::vector<std::string> cmd_top(const std::vector<std::string> &tokens,
                                 const Store &st);
std::vector<std::string> cmd_stats(const std::vector<std::string> &tokens,
                                   const Store &st);

std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store &st, History &hist);
std::vector<std::string> run_stream(std::istream &input);

#endif
