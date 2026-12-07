#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

const int MAX_TERRITORIES = 256;

struct ParseInt {
    bool ok;
    int value;
};

struct Territory {
    string id;
    string owner;
    string terrain;
    int troops;
    int gold;
    int power;
    int turn;
};

struct World {
    map<string, Territory> items;
    int turn;
    World();
    void reset();
    Territory *get(const string &id);
    void put(const string &id, const Territory &rec);
    void drop(const string &id);
    int count() const;
    vector<string> ids() const;
    vector<string> owners() const;
    map<string, Territory> snapshot() const;
    void restore(const map<string, Territory> &snap);
};

struct History {
    vector<pair<string, map<string, Territory>>> stack;
    History();
    int depth() const;
    bool is_empty() const;
    void push(const string &name, const map<string, Territory> &snap);
    string undo(World &world);
};

vector<string> tokenize(const string &line);
string to_upper(const string &s);
ParseInt parse_integer(const string &tok);
ParseInt parse_nonneg(const string &tok);
int terrain_mul(const string &name);
int terrain_cost(const string &name);
int unit_mul(const string &name);
bool is_terrain(const string &name);
bool is_unit(const string &name);

Territory make_record(const string &owner, const string &terrain, int troops, int gold, int turn);
int compute_power(const Territory &rec);
void recompute_power(Territory &rec);

string do_init(World &world, History &hist, const vector<string> &args);
string do_recruit(World &world, History &hist, const vector<string> &args);
string do_move(World &world, History &hist, const vector<string> &args);
string do_attack(World &world, History &hist, const vector<string> &args);

string do_state(World &world, const vector<string> &args);
string do_query(World &world, const vector<string> &args);
bool owned_by(const Territory &rec, const string &owner);
int territory_total_power(const Territory &rec);

bool compare_power(const Territory &left, const Territory &right);
vector<pair<string, Territory>> rank_territories(const World &world);
vector<pair<string, Territory>> top_territories(const World &world, int limit);
pair<string, int> strongest_owner(const World &world);

vector<int> totals(const World &world);
vector<string> do_stats(const World &world);
int average_power(const World &world);
vector<int> report_owner(const World &world, const string &owner);

int run_engine();

#endif
