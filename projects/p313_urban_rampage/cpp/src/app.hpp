#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <set>

namespace urb {

const int MAX_HEAT = 10000;
const int MAX_CREW = 999;
const int MAX_CRIMES = 1000000;
const int MAX_LEVEL = 9;
const int UNDO_MAX = 64;

struct District {
    int id;
    std::string name;
    int heat;
    int crew;
    int crimes;
    int level;

    District();
    District(int did, const std::string &label, int h, int c, int cr, int lv);
};

struct Entry {
    bool create;
    District snap;
};

struct World {
    int seed;
    int capacity;
    int heatLimit;
    int tick;
    bool hasInit;
    std::map<int, District> districts;

    World();

    void reset(int sd, int cap, int limit);
    void clear();
    int size() const;
    District *find(int did);
    District *findByName(const std::string &label);
    bool add(const District &node);
    bool remove(int did);
    std::vector<District> ordered() const;
};

struct History {
    std::vector<Entry> entries;

    History();

    void clear();
    int depth() const;
    void recordCreate(const District &snap);
    void recordUpdate(const District &snap);
    int undo(int count, World &world);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool parse_range(const std::string &tok, int lo, int hi, int &out);
bool valid_name(const std::string &tok);
int clamp_int(int value, int lo, int hi);

std::string parse_add(const std::vector<std::string> &tok, District &out);
std::string parse_act(const std::vector<std::string> &tok, int &did, std::string &kind, int &mag);
void compute_act(const District &node, const std::string &kind, int mag,
                 int &heat, int &crew, int &crimes);
std::vector<std::string> apply_add(World &world, const District &node, History &hist, int &ticks);
std::vector<std::string> apply_act(World &world, int did, const std::string &kind, int mag,
                                  History &hist, int &ticks);

std::vector<std::string> query_dispatch(World &world, const std::vector<std::string> &tok);
std::vector<std::string> rank_cmd(World &world, const std::vector<std::string> &tok);
std::string stats_line(const World &world);
std::string state_line(const World &world, const History &hist);
std::string row_line(const District &node);

bool dispatch(World &world, History &hist, const std::string &line, std::vector<std::string> &out);

}  // namespace urb
