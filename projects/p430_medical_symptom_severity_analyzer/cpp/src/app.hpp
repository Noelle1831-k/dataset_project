#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Record {
    int id;
    std::string sym;
    int day;
    int severity;
    int duration;
};

struct Action {
    std::string kind;
    Record rec;
};

struct Store {
    std::vector<Record> records;
    int next_id;
    Store();
    Record *find_id(int record_id);
    Record *find_pair(const std::string &sym, int day);
    Record add(const std::string &sym, int day, int severity, int duration);
    bool remove_id(int record_id);
    bool replace(const Record &rec);
    bool restore(const Record &rec);
    std::vector<Record> sorted_records() const;
    std::vector<Record> matching(const std::string &sym) const;
};

struct UndoResult {
    bool ok;
    std::string error;
    std::string kind;
    int id;
};

class History {
public:
    void record(const Action &action);
    bool empty() const;
    UndoResult undo(Store &store);

private:
    std::vector<Action> stack_;
};

struct MutationResult {
    bool ok;
    std::string error;
    Action action;
};

bool parse_integer(const std::string &text, int &value);
bool is_sym(const std::string &text);
bool valid_day(int value);
bool valid_severity(int value);
bool valid_duration(int value);
std::vector<std::string> tokenize(const std::string &line);

MutationResult create_record(Store &store, const std::string &sym, int day,
                             int severity, int duration);
MutationResult update_record(Store &store, int record_id, int severity,
                             int duration);
MutationResult delete_record(Store &store, int record_id);

int lower_bound_day(const std::vector<Record> &records, int target);
std::vector<Record> filter_range(Store &store, const std::string &sym,
                                 int start_day, int end_day);

std::vector<Record> rank_all(Store &store, const std::string &sym);
std::vector<Record> top_k(const std::vector<Record> &rows, int limit);
std::vector<Record> rank_records(Store &store, int limit,
                                 const std::string &sym);

int severity_median_x100(const std::vector<int> &values);
std::string compute_stats(Store &store, const std::string &sym);

std::vector<std::string> format_rows(const std::vector<Record> &rows);
std::vector<std::string> handle_command(const std::vector<std::string> &tokens,
                                        Store &store, History &history);

#endif
