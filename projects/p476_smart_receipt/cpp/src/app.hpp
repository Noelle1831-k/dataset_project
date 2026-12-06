#ifndef APP_HPP
#define APP_HPP
#include <cstddef>
#include <cstdint>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int CAPACITY = 2048;
const int MAX_ID_LEN = 12;
const int MAX_NAME_LEN = 24;
const int MAX_CAT_LEN = 16;
const int HISTORY_LIMIT = 4096;
const int RANK_LIMIT = 100;
const long long MAX_AMOUNT = 100000000;

struct Receipt {
    std::string rid;
    long long date;
    std::string merchant;
    long long amount;
    std::string category;
    Receipt();
    Receipt(const std::string &id, long long day, const std::string &shop,
            long long cents, const std::string &cat);
};

struct Store {
    std::map<std::string, Receipt> items;
    bool has(const std::string &rid) const;
    Receipt *get(const std::string &rid);
    bool full() const;
    Receipt *insert_new(const std::string &rid, long long date,
                        const std::string &merchant, long long amount,
                        const std::string &category);
    bool restore(const Receipt &snapshot);
    bool remove(const std::string &rid);
    std::vector<std::string> ids() const;
    std::vector<Receipt> all_items() const;
};

struct Frame {
    std::string op;
    std::string rid;
    std::string field;
    long long old_num;
    std::string old_text;
    Receipt snap;
    Frame();
};

struct History {
    std::vector<Frame> frames;
    void record_add(const Receipt &receipt);
    void record_upd(const Receipt &receipt, const std::string &field);
    void record_del(const Receipt &receipt);
    std::string undo(Store &store);
};

bool parse_id(const std::string &tok, std::string &out);
bool parse_name(const std::string &tok, int limit, std::string &out);
bool parse_category(const std::string &tok, bool allow_star, std::string &out);
bool parse_int(const std::string &tok, long long low, long long high, long long &out);
bool parse_date(const std::string &tok, long long &out);
bool parse_amount(const std::string &tok, bool allow_zero, long long &out);
int days_in_month(int year, int month);
std::string format_date(long long value);
std::vector<std::string> tokenize(const std::string &line);

std::string apply_add(Store &store, History &history,
                      const std::vector<std::string> &args);
std::string apply_upd(Store &store, History &history,
                      const std::vector<std::string> &args);
std::string apply_del(Store &store, History &history,
                      const std::vector<std::string> &args);

std::string project(const Receipt &receipt);
bool in_window(const Receipt &receipt, const std::string &category,
               long long date_lo, long long date_hi,
               long long amount_lo, long long amount_hi);
std::vector<Receipt> scan(const Store &store, const std::string &category,
                          long long date_lo, long long date_hi,
                          long long amount_lo, long long amount_hi);
bool compare_ranked(const Receipt &left, const Receipt &right);
std::vector<std::string> handle_get(Store &store,
                                    const std::vector<std::string> &args);
std::vector<std::string> handle_list(Store &store,
                                     const std::vector<std::string> &args);

std::vector<Receipt> order_by_rank(std::vector<Receipt> items);
std::vector<Receipt> select_top(const Store &store, long long k,
                                const std::string &category,
                                long long date_lo, long long date_hi);
std::vector<std::string> handle_top(const Store &store,
                                    const std::vector<std::string> &args);

long long median_of(const std::vector<long long> &values);
std::vector<long long> summarize(const std::vector<Receipt> &items);
std::vector<std::string> handle_stat(const Store &store,
                                     const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens);
int run_stream();
#endif
