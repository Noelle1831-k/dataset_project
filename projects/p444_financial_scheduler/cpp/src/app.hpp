#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

constexpr int kCapacity = 2000;

struct Entry {
    std::string id;
    std::string kind;
    int amount = 0;
    int day = 0;
    std::string category;

    Entry clone() const;
    std::string line() const;
};

struct Store {
    std::vector<Entry> rows;
    std::size_t capacity = kCapacity;
};

struct Record {
    std::string op;
    std::string id;
    Entry prev;
    bool has_prev = false;
};

bool split_line(const std::string &line, std::string &command, std::vector<std::string> &args);
bool parse_uint(const std::string &text, int low, int high, int &out);
bool parse_day(const std::string &text, int &out);
bool parse_amount(const std::string &text, int &out);
bool parse_kind(const std::string &text, std::string &out);
bool valid_token(const std::string &text);
bool valid_id(const std::string &text);
bool valid_category(const std::string &text);

Store make_store();
std::size_t row_count(const Store &store);
bool has_room(const Store &store);
int find_index(const Store &store, const std::string &ident);
Entry *find_row(Store &store, const std::string &ident);
void put_row(Store &store, const Entry &entry);
bool drop_row(Store &store, const std::string &ident, Entry &out);

std::string add_entry(Store &store, const std::string &ident, const std::string &kind, int amount, int day, const std::string &category, Record &record);
std::string update_entry(Store &store, const std::string &ident, int amount, int day, const std::string &category, Record &record);
std::string delete_entry(Store &store, const std::string &ident, Record &record);

std::size_t history_depth(const std::vector<Record> &stack);
void push_record(std::vector<Record> &stack, const Record &record);
void apply_inverse(Store &store, const Record &record);
bool undo_last(Store &store, std::vector<Record> &stack, Record &record);

bool in_window(const Entry &entry, int low, int high);
bool matches_kind(const Entry &entry, const std::string &kind);
std::vector<Entry> scan(const Store &store, int low, int high, const std::string &kind);
std::vector<Entry> list_schedule(const Store &store, int low, int high, const std::string &kind);
std::vector<Entry> collect_category(const Store &store, int low, int high, const std::string &category);

bool rank_less(const Entry &left, const Entry &right);
std::vector<Entry> ordered_entries(const Store &store, int low, int high, const std::string &kind);
std::vector<Entry> trim_top(const std::vector<Entry> &found, int limit);
void rank_schedule(const Store &store, int low, int high, int limit, const std::string &kind, std::vector<Entry> &shown, int &total);

std::string summary_line(const Store &store, int low, int high);

#endif
