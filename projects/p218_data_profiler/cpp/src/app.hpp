#pragma once

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>

constexpr int MAX_TOKEN = 64;
constexpr int MAX_ID = 100000;
constexpr int MAX_SCORE = 1000;
constexpr int MAX_RECORDS = 4096;
constexpr int MAX_HISTORY = 5000;
constexpr int MAX_LIMIT = 4096;

struct Record {
    int id;
    std::string name;
    int score;
    std::string city;
    Record();
    Record(int id, const std::string &name, int score, const std::string &city);
    Record copy() const;
    bool missing(const std::string &field) const;
};

struct Store {
    std::map<int, Record> rows;
    int count() const;
    bool get(int id, Record &out) const;
    bool insert(const Record &record);
    bool remove(int id, Record &out);
    bool replace(const Record &record);
    std::vector<Record> all() const;
};

enum class ActionKind {
    Create,
    Update,
    Delete
};

struct HistoryEntry {
    ActionKind kind;
    Record snapshot;
    HistoryEntry();
    HistoryEntry(ActionKind kind, const Record &snapshot);
};

struct History {
    std::vector<HistoryEntry> stack;
    void record(ActionKind kind, const Record &snapshot);
    bool undo(Store &store, HistoryEntry &entry);
};

struct ParsedCommand {
    bool valid;
    std::string command;
    std::vector<std::string> args;
    ParsedCommand();
};

std::vector<std::string> split_line(const std::string &line);
bool parse_integer(const std::string &text, long long &out);
bool parse_id(const std::string &text, int &out);
bool parse_score(const std::string &text, int &out);
bool validate_text(const std::string &text, std::string &out);
bool valid_field(const std::string &field);
ParsedCommand parse_command(const std::vector<std::string> &tokens);

std::string create_row(Store &store, History &history, const std::vector<std::string> &args);
std::string update_row(Store &store, History &history, const std::vector<std::string> &args);
std::string delete_row(Store &store, History &history, const std::vector<std::string> &args);
std::string apply_undo(Store &store, History &history);

bool score_match(int score, const std::string &op, const std::string &raw);
bool text_match(const std::string &value, const std::string &op, const std::string &target);
std::vector<Record> run_query(const Store &store, const std::string &field,
    const std::string &op, const std::string &target);

bool compare_rows(const Record &left, const Record &right);
std::vector<Record> eligible_rows(const Store &store);
std::vector<Record> order_rows(const std::vector<Record> &rows);
std::vector<Record> rank_rows(const Store &store, int limit);
bool parse_limit(const std::string &text, int &out);

int lower_median(const std::vector<int> &values);
std::vector<std::string> profile_report(const Store &store);
