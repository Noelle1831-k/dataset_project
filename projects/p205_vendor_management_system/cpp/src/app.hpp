#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

const int MAX_NAME = 32;
const int MAX_SCORE = 1000;
const long long MAX_SPEND = 100000000LL;
const int MAX_DELTA = 500;
const int MAX_ID = 1000000000;
const int MAX_HISTORY = 64;

enum ErrorCode {
    ERR_NONE = 0,
    ERR_SYNTAX_CODE,
    ERR_ARG_CODE,
    ERR_RANGE_CODE
};

struct Vendor {
    int id;
    std::string name;
    std::string tier;
    int score;
    long long spend;
};

struct Store {
    std::map<int, Vendor> vendors;
};

struct History {
    std::vector<std::vector<Vendor> > frames;
};

struct UpdateArgs {
    int id;
    std::string field;
    std::string text;
    long long number;
    bool numeric;
};

struct TopArgs {
    int limit;
    std::string tier;
    bool filtered;
};

const char *error_text(ErrorCode code);
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool parse_uint(const std::string &text, long long &value);
bool valid_name(const std::string &text);
bool valid_tier(const std::string &text);
bool valid_field(const std::string &text);
bool in_range(long long value, long long low, long long high);
ErrorCode parse_add(const std::vector<std::string> &tokens, Vendor &out);
ErrorCode parse_update(const std::vector<std::string> &tokens, UpdateArgs &out);
ErrorCode parse_review(const std::vector<std::string> &tokens, int &id, int &delta);
ErrorCode parse_id(const std::string &text, int &id);
ErrorCode parse_top(const std::vector<std::string> &tokens, TopArgs &out);
ErrorCode parse_list(const std::vector<std::string> &tokens, std::string &tier);
ErrorCode parse_alerts(const std::vector<std::string> &tokens);

int store_count(const Store &store);
bool store_has(const Store &store, int id);
Vendor *store_get(Store &store, int id);
void store_put(Store &store, const Vendor &vendor);
bool store_remove(Store &store, int id);
std::vector<int> store_ids(const Store &store);
std::vector<Vendor> store_clone(const Store &store);
void store_load(Store &store, const std::vector<Vendor> &items);
int store_tier_count(const Store &store, const std::string &tier);

void add_vendor(Store &store, const Vendor &vendor);
bool update_vendor(Store &store, const UpdateArgs &args);
bool delete_vendor(Store &store, int id);
int review_vendor(Store &store, int id, int delta);
bool is_alert(const Vendor &vendor);

std::vector<Vendor> list_by_tier(Store &store, const std::string &tier);
std::vector<Vendor *> alert_vendors(Store &store);
Vendor *find_vendor(Store &store, int id);
int alert_count(Store &store);

bool compare_rows(const Vendor *left, const Vendor *right);
void sort_rows(std::vector<Vendor *> &rows);
std::vector<Vendor *> top_vendors(Store &store, int limit, bool filtered,
                                  const std::string &tier);

long long total_spend(const Store &store);
long long total_score(const Store &store);
int median_score(const Store &store);
std::string format_row(const Vendor &vendor);
std::vector<std::string> format_rows(const std::vector<Vendor *> &rows);
std::vector<int> tier_totals(const Store &store);
std::vector<std::string> report_lines(Store &store);

void history_record(History &history, const Store &store);
bool history_undo(History &history, Store &store);
int history_depth(const History &history);
void history_clear(History &history);

#endif
