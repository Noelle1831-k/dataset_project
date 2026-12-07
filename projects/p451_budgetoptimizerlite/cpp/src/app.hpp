#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MIN_AMOUNT = 0;
const int MAX_AMOUNT = 100000000;
const int MIN_PRIO = 1;
const int MAX_PRIO = 100;
const int MAX_STEPS = 64;
const int MAX_HISTORY = 128;

struct Entry {
    std::string eid;
    std::string kind;
    int amount;
    std::string cat;
    int goal;
    int prio;

    Entry();
    Entry(const std::string &id, const std::string &k, int amt,
          const std::string &c, int g, int p);
    int balance() const;
};

struct Record {
    int op;
    std::string eid;
    Entry prev;
};

struct Store {
    std::map<std::string, Entry> entries;
    std::vector<Record> history;
    int seq;

    Store();
    int count() const;
    Entry *find(const std::string &eid);
    bool has(const std::string &eid) const;
    void insert(const Entry &entry);
    bool remove_entry(const std::string &eid, Entry &out);
    std::vector<std::string> ids_sorted() const;
    std::vector<Entry> by_category(const std::string &cat) const;
    std::vector<Entry> expenses() const;
    std::vector<Entry> incomes() const;
    void push_history(const Record &rec);
    bool pop_history(Record &out);
};

std::vector<std::string> tokenize(const std::string &line);
bool is_blank(const std::string &line);
bool is_comment(const std::string &line);

std::string parse_id_tok(const std::string &text, std::string &out);
std::string parse_kind_tok(const std::string &text, std::string &out);
std::string parse_amount_tok(const std::string &text, int &out);
std::string parse_prio_tok(const std::string &text, int &out);
std::string parse_count_tok(const std::string &text, int upper, int &out);
std::string parse_cat_tok(const std::string &text, std::string &out);
std::string parse_selector_tok(const std::string &text, std::string &out);

std::string add_entry(Store &st, const std::vector<std::string> &tokens);
std::string set_field(Store &st, const std::vector<std::string> &tokens);
std::string del_entry(Store &st, const std::vector<std::string> &tokens);

std::string undo(Store &st, const std::vector<std::string> &tokens);
int pending(const Store &st);

std::string row_of(const Entry &e);
std::vector<std::string> list_entries(Store &st, const std::vector<std::string> &tokens);
std::vector<std::string> list_category_rows(Store &st, const std::string &cat);
std::vector<Entry> in_band(Store &st, int low, int high);
std::vector<Entry> over_goal(Store &st);

long long score_of(const Entry &e);
std::vector<Entry> rank_rows(const std::vector<Entry> &entries,
                             const std::string &selector, int topn);
std::vector<std::string> format_rows(const std::vector<Entry> &rows);
std::vector<std::string> rank(Store &st, const std::vector<std::string> &tokens);

std::vector<std::string> stats(Store &st, const std::vector<std::string> &tokens);

std::vector<std::string> route(Store &st, const std::vector<std::string> &tokens);
int run_lines(const std::vector<std::string> &lines, std::vector<std::string> &out);

#endif
