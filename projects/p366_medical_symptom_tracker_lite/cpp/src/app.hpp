#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

const int MAX_ENTRIES = 512;
const int MAX_HISTORY = 1024;
const int BASIS = 10000;
const int RISK_SCALE = 1000;
const int RISK_DEN = 1440;

struct Entry {
    int id;
    int day;
    std::string symptom;
    int severity;
    int duration;
};

struct HistRec {
    int id;
    bool existed;
    Entry prior;
};

struct App {
    std::vector<Entry> records;
    std::vector<HistRec> history;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool parse_range(const std::string &tok, int lo, int hi, int &out);
bool is_symptom(const std::string &tok);
bool is_selector(const std::string &tok);
bool starts_with(const std::string &text, const std::string &prefix);

// store.cpp
int find_index(const App &app, int id);
Entry *by_id(App &app, int id);
bool append_record(App &app, const Entry &item);
void remove_at(App &app, int index);
int record_count(const App &app);

// mutations.cpp
void handle_add(App &app, const std::vector<std::string> &toks);
void handle_update(App &app, const std::vector<std::string> &toks);
void handle_del(App &app, const std::vector<std::string> &toks);

// history.cpp
void hist_record(App &app, int id, const Entry *prior);
void handle_undo(App &app);
bool restore_snapshot(App &app, const HistRec &top);

// query.cpp
bool matches(const Entry &item, const std::string &selector);
int collect_matches(App &app, const std::string &selector, int *out);
bool listing_less(const Entry &left, const Entry &right);
void handle_list(App &app, const std::vector<std::string> &toks);
int count_symptoms(const App &app);

// ranking.cpp
int risk_score(const Entry &item);
bool rank_less(const Entry &left, const Entry &right);
void handle_rank(App &app, const std::vector<std::string> &toks);

// analytics.cpp
int mean_severity(const int *values, int n);
int median_severity(const int *values, int n);
std::string peak_symptom(const App &app);
void handle_stats(App &app);
void handle_trend(App &app, const std::vector<std::string> &toks);

#endif
