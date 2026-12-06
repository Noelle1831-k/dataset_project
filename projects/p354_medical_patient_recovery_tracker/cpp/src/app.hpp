#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

struct Patient {
    std::string id;
    std::string name;
    std::string plan;
    long long age;
    long long adh;
    long long phy;
    long long fol;
};

struct Store {
    std::map<std::string, Patient> by_id;
    std::vector<std::string> order;
};

struct Entry {
    std::string kind;
    std::string id;
    bool has_record;
    Patient record;
};

struct History {
    std::vector<Entry> stack;
    long long dropped;
};

const long long LOW_AGE = 0;
const long long HIGH_AGE = 130;
const long long LOW_BP = 0;
const long long HIGH_BP = 10000;
const int MAX_DEPTH = 4096;

std::vector<std::string> tokenize(const std::string &line);
bool is_int_text(const std::string &text);
bool to_int(const std::string &text, long long &value);
bool in_range(long long value, long long low, long long high);
bool valid_plan(const std::string &token);
bool valid_kind(const std::string &token);
bool valid_op(const std::string &token);
bool valid_num_field(const std::string &token);
bool valid_text_field(const std::string &token);
bool compare_values(long long left, const std::string &op, long long right);

Patient make_patient(const std::string &pid, const std::string &name,
                     long long age, const std::string &plan,
                     long long adh, long long phy, long long fol);
long long score_of(const Patient &record);
std::string tier_of(long long score);
bool store_has(const Store &store, const std::string &pid);
Patient *store_get(Store &store, const std::string &pid);
bool store_insert(Store &store, const Patient &record);
bool store_remove(Store &store, const std::string &pid, Patient &out);
void store_sort_ids(Store &store);
std::vector<Patient> store_records(const Store &store);
std::vector<Patient> store_filter_plan(const Store &store, const std::string &plan);
long long field_value(const Patient &record, const std::string &field);

std::string cmd_add(Store &store, const std::vector<std::string> &args, Entry &entry);
std::string cmd_milestone(Store &store, const std::vector<std::string> &args, Entry &entry);
std::string cmd_update(Store &store, const std::vector<std::string> &args, Entry &entry);
std::string cmd_delete(Store &store, const std::vector<std::string> &args, Entry &entry);
std::string describe(const Patient &record);

void history_push(History &history, const Entry &entry);
std::string history_undo(History &history, Store &store);
int history_replay(History &history, Store &store, int times);

std::string run_query(Store &store, const std::vector<std::string> &args);
std::string run_rank(Store &store, const std::vector<std::string> &args);
std::string run_stats(Store &store, const std::vector<std::string> &args);

std::vector<Patient> rank_order(const std::vector<Patient> &records,
                                const std::string &field, int direction);
std::vector<Patient> top_k(Store &store, long long k, const std::string &field);

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens);

#endif
