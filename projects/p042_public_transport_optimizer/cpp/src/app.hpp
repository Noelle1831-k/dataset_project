#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const int ID_MAX = 16;
const int MAX_MINUTES = 100000;
const int MAX_FARE = 100000;
const int MAX_DIST = 100000;
const int MAX_HOPS = 12;
const int MAX_STOPS = 128;
const int MAX_ROUTES = 512;
const int MAX_HISTORY = 512;

struct Stop {
    std::string id;
    int zone;
};

struct Route {
    std::string id;
    std::string from;
    std::string to;
    int minutes;
    int fare;
    int dist;
};

struct Store {
    std::map<std::string, Stop> stops;
    std::map<std::string, Route> routes;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    Route route;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct PlanState {
    std::vector<int> totals;
    std::vector<std::string> path;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_comment(const std::vector<std::string> &tokens);
bool parse_integer(const std::string &token, int &value);
bool in_range(int value, int low, int high);
bool valid_id(const std::string &token);
std::string upper_copy(const std::string &text);

bool store_has_stop(const Store &store, const std::string &stop_id);
bool store_has_route(const Store &store, const std::string &route_id);
const Route *store_get_route(const Store &store, const std::string &route_id);
int store_stop_count(const Store &store);
int store_route_count(const Store &store);
bool store_add_stop(Store &store, const std::string &stop_id, int zone);
int store_remove_stop(Store &store, const std::string &stop_id);
bool store_add_route(Store &store, const Route &route);
bool store_remove_route(Store &store, const std::string &route_id);
std::vector<std::string> store_stop_ids(const Store &store);
std::vector<std::string> store_route_ids(const Store &store);
int store_out_degree(const Store &store, const std::string &stop_id);
int store_in_degree(const Store &store, const std::string &stop_id);
int store_zone_count(const Store &store);

bool parse_route_numbers(const std::string &minutes_token, const std::string &fare_token,
                         const std::string &dist_token, Route &target, std::string &code);
std::string mutation_stop_add(Store &store, History &history, const std::vector<std::string> &args);
std::string mutation_route_add(Store &store, History &history, const std::vector<std::string> &args);
std::string mutation_route_upd(Store &store, History &history, const std::vector<std::string> &args);
std::string mutation_route_del(Store &store, History &history, const std::vector<std::string> &args);

void history_record(History &history, const std::string &kind, const std::string &id, const Route *route);
std::string history_undo(History &history, Store &store);

bool plan_journey(const Store &store, const std::string &src, const std::string &dst,
                  const std::string &criterion, int max_hops, PlanState &out);
std::vector<Route> query_departures(const Store &store, const std::string &stop_id, int max_minutes);

int ranking_metric(const Store &store, const std::string &stop_id, const std::string &metric);
void ranking_top_stops(const Store &store, int k, const std::string &metric,
                       std::vector<std::pair<std::string, int> > &rows);

std::string analytics_summarize(const Store &store);

std::string dispatch_command(Store &store, History &history, const std::vector<std::string> &tokens);
int run_stream(std::istream &in, std::ostream &out);

#endif
