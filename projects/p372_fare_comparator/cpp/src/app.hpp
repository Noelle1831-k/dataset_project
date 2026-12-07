#pragma once
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

constexpr int MAX_ID = 16;
constexpr int MAX_PLANS = 128;
constexpr int MAX_TRIPS = 128;
constexpr int MAX_HISTORY = 2048;
constexpr int MAX_LIMIT = 50;

struct Plan {
    std::string id;
    std::string mode;
    long long base = 0;
    long long per_km = 0;
    long long per_min = 0;
    long long discount = 0;
};

struct Trip {
    std::string id;
    long long distance = 0;
    long long duration = 0;
    long long passengers = 0;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    bool has_plan = false;
    Plan plan;
};

struct Store {
    std::map<std::string, Plan> plans;
    std::map<std::string, Trip> trips;
};

struct History {
    std::vector<HistoryEntry> entries;
    void record(const std::string &kind, const std::string &id, const Plan *plan);
    std::string undo(Store &store, long long steps);
};

struct CompareArgs {
    std::string trip_id;
    std::string mode;
    int limit = 5;
    std::string error;
};

struct RankedRow {
    std::string id;
    std::string mode;
    long long total = 0;
};

struct ModeCounts {
    long long public_count = 0;
    long long rideshare_count = 0;
    long long taxi_count = 0;
};

struct Stats {
    long long plans = 0;
    long long trips = 0;
    long long quotes = 0;
    long long minimum = 0;
    long long maximum = 0;
    long long total = 0;
    long long average = 0;
    ModeCounts modes;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &text);
bool parse_ll(const std::string &text, long long low, long long high, long long &out);
std::string normalize_mode(const std::string &text);
long long parse_limit(const std::string &text);
CompareArgs split_compare(const std::vector<std::string> &tokens);

Plan *find_plan(Store &store, const std::string &id);
Trip *find_trip(Store &store, const std::string &id);
bool has_plan(Store &store, const std::string &id);
std::string put_plan(Store &store, const Plan &plan);
std::string remove_plan(Store &store, const std::string &id);
std::vector<Plan> all_plans(Store &store);
std::string add_trip(Store &store, const Trip &trip);
std::string remove_trip(Store &store, const std::string &id);
std::vector<Trip> all_trips(Store &store);

std::string add_plan(Store &store, History &history, const std::vector<std::string> &tokens);
std::string update_plan(Store &store, History &history, const std::vector<std::string> &tokens);
std::string delete_plan(Store &store, History &history, const std::vector<std::string> &tokens);
std::string add_trip_command(Store &store, History &history, const std::vector<std::string> &tokens);
std::string parse_undo(const std::vector<std::string> &tokens, long long &steps);

std::vector<Plan> visible_plans(Store &store, const std::string &mode);
std::vector<Trip> visible_trips(Store &store);
ModeCounts mode_counts(const std::vector<Plan> &plans);
std::string parse_stats_mode(const std::vector<std::string> &tokens, std::string &mode);

std::string compare_fares(Store &store, const CompareArgs &args, std::vector<RankedRow> &rows);
std::vector<long long> ranks_with_ties(const std::vector<RankedRow> &rows);
RankedRow *best_row(std::vector<RankedRow> &rows);

long long ceil_div(long long value, long long divisor);
long long compute_total(const Plan &plan, const Trip &trip);
Stats summarize(Store &store, const std::string &mode);
std::vector<std::string> format_stats(const Stats &stats);
