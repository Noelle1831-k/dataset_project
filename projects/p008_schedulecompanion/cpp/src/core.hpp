#ifndef CORE_HPP
#define CORE_HPP

#include <vector>
#include <deque>
#include <string>
#include "algo.hpp"
using namespace std;

struct Engine {
    vector<Task> tasks;
    deque<string> history;
    deque<vector<Task>> snaps;
    vector<string> pending;
};

vector<string> split_ws(const string &line);
vector<string> trim_split(const string &raw);
bool parse_int(const string &token, int &value);
bool valid_range(int value, int lo, int hi);
vector<pair<int, int>> collect_intervals(const vector<Task> &tasks);
vector<Task *> by_id(Engine &e);
bool take_snapshot(Engine &e, vector<Task> &snap);
double fmt_value(double value);
string fmt2(double value);

#endif
