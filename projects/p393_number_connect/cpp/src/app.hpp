#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Pos {
    int r;
    int c;
};

struct Store {
    bool initialized;
    int rows;
    int cols;
    int target;
    std::vector<std::vector<int>> cells;
    std::vector<Pos> path;

    Store();
    void reset(int new_rows, int new_cols, int new_target);
    bool in_bounds(int r, int c) const;
    int get(int r, int c) const;
    bool put(int r, int c, int value);
    bool path_contains(int r, int c) const;
    Pos path_last() const;
    bool push_path(int r, int c);
    Pos pop_path();
    int path_sum() const;
    void clear();
};

struct Action {
    std::string kind;
    int r;
    int c;
    int old_value;
};

struct History {
    std::vector<Action> records;
    int undos;
    int steps;

    History();
    void clear();
    bool can_push() const;
    bool record_set(int r, int c, int old_value);
    bool record_step(int r, int c, int value);
};

struct Candidate {
    int rank;
    int r;
    int c;
    int value;
    int mobility;
    int distance;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &out);
bool parse_init(const std::vector<std::string> &parts, int &rows, int &cols, int &target);
bool parse_set(const std::vector<std::string> &parts, int &r, int &c, int &value);
bool parse_step(const std::vector<std::string> &parts, int &r, int &c);
bool parse_query(const std::vector<std::string> &parts, int &r1, int &c1, int &r2, int &c2);
bool parse_top(const std::vector<std::string> &parts, int &limit);

std::string apply_set(Store &store, History &hist, int r, int c, int value);
std::string apply_step(Store &store, History &hist, int r, int c);
std::string undo_last(Store &store, History &hist);

bool query_range_stats(const Store &store, int r1, int c1, int r2, int c2,
                       int &count, int &total, int &smallest, int &largest);
int query_next_value(const Store &store);
std::vector<Candidate> query_candidate_cells(const Store &store);
int query_mobility(const Store &store, int r, int c, int following);
int query_count_occupied(const Store &store);

int rank_center_distance(const Store &store, int r, int c);
std::vector<Candidate> rank_candidates(const Store &store, int limit);

bool analytics_complete(const Store &store);
int analytics_score(const Store &store);
int analytics_placed(const Store &store);
int analytics_average(const Store &store);
std::vector<int> analytics_stats(const Store &store, const History &hist);

#endif
