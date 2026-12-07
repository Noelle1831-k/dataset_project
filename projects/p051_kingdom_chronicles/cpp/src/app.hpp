#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const long long RESOURCE_CAP = 999999;
const int MAX_BUILDING = 20;
const int MAX_TECH = 5;
const int MAX_TURNS = 50;

enum ParseStatus { PARSE_OK = 0, PARSE_BAD_ARG = 1, PARSE_RANGE = 2 };

struct Kingdom {
    std::string kid;
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long turn;
    long long territory;
    long long farms;
    long long mines;
    long long lumberyards;
    long long barracks;
    long long walls;
    long long infantry;
    long long archer;
    long long cavalry;
    long long agriculture;
    long long metallurgy;
    long long logistics;

    Kingdom(const std::string &id, long long g, long long f,
            long long w, long long s);
    long long army() const;
    long long buildings() const;
    long long techs() const;
    long long army_cap() const;
    long long building_count(const std::string &name) const;
    void add_building(const std::string &name, long long qty);
    long long unit_count(const std::string &name) const;
    void add_units(const std::string &name, long long qty);
    long long remove_units(const std::string &name, long long qty);
};

struct Snapshot {
    std::vector<Kingdom> realms;
};

struct Store {
    std::vector<Kingdom> realms;

    Kingdom *find(const std::string &kid);
    bool has(const std::string &kid) const;
    long long count() const;
    bool add(const Kingdom &realm);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct HistoryEntry {
    std::string label;
    Snapshot snap;
};

struct History {
    std::vector<HistoryEntry> stack;

    void push(const std::string &label, const Store &store);
    long long size() const;
    bool empty() const;
    bool undo(Store &store, std::string &label);
};

typedef std::vector<std::string> Lines;

std::vector<std::string> tokenize(const std::string &line);
std::string keyword(const std::string &text);
std::string err(const std::string &code);
bool valid_id(const std::string &text);
bool parse_int(const std::string &text, long long &out);
int int_in_range(const std::string &text, long long low, long long high,
                 long long &out);
const char *status_code(int status);
long long bump(long long value, long long gain);
bool is_building(const std::string &name);
bool is_unit(const std::string &name);
bool is_tech(const std::string &name);
bool building_cost(const std::string &name, long long &gold,
                   long long &wood, long long &stone);
bool unit_cost(const std::string &name, long long &gold,
               long long &food, long long &wood);

Lines cmd_init(Store &store, History &hist,
               const std::vector<std::string> &tokens);
Lines cmd_build(Store &store, History &hist,
                const std::vector<std::string> &tokens);
Lines cmd_research(Store &store, History &hist,
                   const std::vector<std::string> &tokens);
Lines cmd_recruit(Store &store, History &hist,
                  const std::vector<std::string> &tokens);
Lines cmd_attack(Store &store, History &hist,
                 const std::vector<std::string> &tokens);
Lines cmd_tick(Store &store, History &hist,
               const std::vector<std::string> &tokens);
Lines cmd_undo(Store &store, History &hist,
               const std::vector<std::string> &tokens);

long long score_of(const Kingdom &realm);
bool compare_realms(const Kingdom &a, const Kingdom &b);
std::vector<const Kingdom *> ranked(const Store &store);
std::vector<std::string> rank_lines(const Store &store, long long limit);

struct Totals {
    long long gold;
    long long food;
    long long wood;
    long long stone;
    long long army;
    long long territory;
    long long score;
};

Totals summarize(const Store &store);
long long median_score(const Store &store);
std::string format_stats(const Store &store);

std::string format_kingdom(const Kingdom &realm);
Lines dispatch_query(const Store &store, const std::vector<std::string> &tokens);
Lines handle(Store &store, History &hist,
             const std::vector<std::string> &tokens);

#endif
