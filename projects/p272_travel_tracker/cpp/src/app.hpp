#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

struct Trip {
    string id;
    string dest;
    int year;
    int days;
    int rating;
    int cost;
};

struct Store {
    map<string, Trip> trips;
    int size() const;
    bool has(const string &id) const;
    Trip *get(const string &id);
    void add(const Trip &trip);
    void put(const Trip &trip);
    bool remove(const string &id);
    vector<string> ids() const;
    vector<Trip> ordered() const;
};

struct Action {
    string kind;
    Trip snapshot;
    bool active;
};

struct History {
    vector<Action> entries;
    void push(const string &kind, const Trip &trip);
    Action pop();
    bool undo(Store &store, string &affected, string &error);
};

bool tokenize(const string &line, vector<string> &tokens);
bool parseIntStrict(const string &token, long long &value);
bool validName(const string &token, int limit);
bool inBounds(const string &field, long long value);
bool validateAdd(const vector<string> &argv, Trip &trip, string &error);
string validateField(const string &field, const string &token,
                     string &textValue, long long &numValue);

string applyAdd(Store &store, History &history, const Trip &trip);
string applyUpdate(Store &store, History &history, const string &id,
                   const string &field, const string &textValue, long long numValue);
string applyDelete(Store &store, History &history, const string &id);
string routeUpdate(Store &store, History &history, const vector<string> &argv);
string routeDelete(Store &store, History &history, const vector<string> &argv);

string formatTrip(const Trip &trip);
string parseFilter(const vector<string> &argv, string &mode, long long &value);
vector<Trip> selectTrips(Store &store, const string &mode, long long value);
vector<string> renderList(Store &store, const string &mode, long long value);

long long score(const Trip &trip);
vector<Trip> ranked(Store &store);
vector<string> renderRank(Store &store, const vector<string> &argv);

int distinctYears(const vector<Trip> &trips);
int medianRating(const vector<Trip> &trips);
bool bestTrip(const vector<Trip> &trips, Trip &out);
string renderStats(Store &store);
vector<Trip> plannedTrips(vector<Trip> trips);
vector<string> renderPlan(Store &store, const vector<string> &argv);

#endif
