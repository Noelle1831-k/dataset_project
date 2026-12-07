#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_SUITES = 8;
const int MAX_CASES = 24;
const int MAX_HISTORY = 32;
const int MAX_ARITY = 4;
const int MAX_WEIGHT = 10000;
const int MAX_NAME = 16;
const int MAX_GEN = 12;
const int MODULUS = 10007;
const int MIN_ARG = -1000;
const int MAX_ARG = 1000;

struct Case {
    std::string cid;
    int kind;
    int weight;
    std::vector<int> args;
    int expected;
};

struct Suite {
    std::string name;
    int arity;
    int lo;
    int hi;
    int next_id;
    std::vector<Case> cases;
};

struct Store {
    std::vector<Suite> suites;
};

struct History {
    std::vector<Store> stack;
    std::vector<std::string> labels;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
int parse_kind(const std::string &tok);
std::string kind_name(int idx);
bool valid_name(const std::string &tok);
bool parse_vector(const std::vector<std::string> &tokens, int arity, std::vector<int> &out);
bool parse_range(const std::string &lo_tok, const std::string &hi_tok, int &lo_out, int &hi_out);

int expect_of(const std::vector<int> &args);
Suite *store_find(Store &store, const std::string &name);
bool store_put(Store &store, const Suite &suite);
Case *suite_find(Suite &suite, const std::string &cid);

std::string op_suite(Store &store, const std::vector<std::string> &tok);
std::string op_add(Store &store, const std::vector<std::string> &tok);
std::string op_upd(Store &store, const std::vector<std::string> &tok);
std::string op_del(Store &store, const std::vector<std::string> &tok);
std::string op_gen(Store &store, const std::vector<std::string> &tok);

void history_push(History &history, const Store &store, const std::string &label);
int history_depth(const History &history);
bool history_undo(History &history, Store &current, Store &out);

std::string op_list(Store &store, const std::vector<std::string> &tok);
std::string op_find(Store &store, const std::vector<std::string> &tok);

int id_num(const std::string &cid);
bool case_less(const Case &a, const Case &b);
std::vector<const Case *> sort_cases(const Suite &suite, int kind_filter, int min_weight);
std::string format_case(const Case &c);
std::string op_top(Store &store, const std::vector<std::string> &tok);

int median_weight(const Suite &suite);
std::string op_stats(Store &store, const std::vector<std::string> &tok);
std::string csv_line(const Case &c);
std::string json_line(const Case &c);
std::string op_export(Store &store, const std::vector<std::string> &tok);

std::string commit(Store &store, History &history, const std::vector<std::string> &tok);
std::string route(Store &store, History &history, const std::vector<std::string> &tok);

#endif
