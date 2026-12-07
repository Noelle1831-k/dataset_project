#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int kCapacity = 10000;
const long long kIdMin = 1;
const long long kIdMax = 1000000000;
const long long kValueMin = -100000;
const long long kValueMax = 100000;

struct Row {
    int id;
    long long x1;
    long long x2;
    long long y;
    Row();
    Row(int record_id, long long first, long long second, long long target);
};

struct Store {
    std::map<int, Row> rows;
};

struct HistoryAction {
    std::string kind;
    int id;
    Row old_row;
};

struct History {
    std::vector<HistoryAction> actions;
};

struct Neighbor {
    int id;
    long long y;
    long long distance;
};

struct Stats {
    int count;
    long long mean_x1;
    long long mean_x2;
    long long mean_y;
    int median_y;
    int min_y;
    int max_y;
    Stats();
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int_bounded(const std::string &text, long long low,
                       long long high, long long &value);
bool parse_id(const std::string &text, int &value);
bool parse_value(const std::string &text, int &value);
bool parse_k(const std::string &text, int &value);

int store_size(const Store &store);
Row *store_find(Store &store, int record_id);
bool store_add(Store &store, const Row &row);
bool store_replace(Store &store, const Row &row);
bool store_remove(Store &store, int record_id);
std::vector<Row> store_rows(const Store &store);

std::string mut_add(Store &store, History &history, int record_id,
                    int x1, int x2, int y);
std::string mut_update(Store &store, History &history, int record_id,
                       int x1, int x2, int y);
std::string mut_delete(Store &store, History &history, int record_id);

void history_record_add(History &history, int record_id);
void history_record_update(History &history, const Row &old_row);
void history_record_delete(History &history, const Row &old_row);
std::string history_undo(Store &store, History &history);

bool in_range(const Row &row, int low, int high);
std::vector<Row> query_range(const Store &store, int low, int high);
std::string query_reply(const std::vector<Row> &rows);
std::vector<int> row_ids(const std::vector<Row> &rows);

long long squared_distance(const Row &row, int x1, int x2);
std::vector<Neighbor> nearest(const Store &store, int x1, int x2, int k);
int lower_median(const std::vector<Neighbor> &neighbors);
std::string prediction_reply(const Store &store, int k, int x1, int x2);

long long floor_div(long long total, long long count);
void stats_snapshot(const Store &store, Stats &stats);
std::string stats_reply(const Store &store);

#endif
