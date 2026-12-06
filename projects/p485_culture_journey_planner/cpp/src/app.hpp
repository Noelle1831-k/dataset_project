#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using std::string;
using std::vector;

struct Site {
    string id;
    string country;
    string kind;
    int rating = 0;
    int fee = 0;
    int duration = 0;
};

struct Visit {
    string site;
    int day = 0;
};

struct Trip {
    string id;
    string country;
    int start = 0;
    int days = 0;
    int budget = 0;
    vector<Visit> visits;
};

struct HistoryEntry {
    string action;
    string site;
    string trip;
    int day = 0;
    int old_rating = 0;
};

const int MAX_SITES = 200;
const int MAX_TRIPS = 100;
const int MAX_VISITS = 120;
const int HISTORY_LIMIT = 512;

struct State {
    vector<Site> sites;
    vector<Trip> trips;
    vector<HistoryEntry> history;

    Site *find_site(const string &site_id);
    Trip *find_trip(const string &trip_id);
    void add_site(const Site &record);
    void add_trip(const Trip &record);
    void drop_site(const string &site_id);
    void drop_trip(const string &trip_id);
    Visit *find_visit(Trip &trip, const string &site_id);
    int visit_count(const Trip &trip) const;
    int day_load(Trip &trip, int day);
    int spent(Trip &trip);
    void record(const HistoryEntry &entry);
    bool pop_record(HistoryEntry &out);
    vector<Site> site_list() const;
};

vector<string> tokenize(const string &line);
bool parse_int(const string &token, int low, int high, int &out);
bool valid_id(const string &token);
bool valid_country(const string &token);
bool valid_kind(const string &token);

string cmd_add_site(State &state, const vector<string> &parts);
string cmd_add_trip(State &state, const vector<string> &parts);
string cmd_plan(State &state, const vector<string> &parts);
string cmd_unplan(State &state, const vector<string> &parts);
string cmd_rate(State &state, const vector<string> &parts);
string cmd_undo(State &state);
string cmd_query(State &state, const vector<string> &parts);
string cmd_find(State &state, const vector<string> &parts);
int site_value(const Site &site);
string cmd_top(State &state, const vector<string> &parts);
string cmd_stats(State &state, const vector<string> &parts);

#endif
