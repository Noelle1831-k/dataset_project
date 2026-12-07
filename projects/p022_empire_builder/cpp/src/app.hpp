#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>

const int BUILDING_COUNT = 5;
const int UNIT_COUNT = 3;

extern const char *BUILDING_ORDER[BUILDING_COUNT];
extern const char *UNIT_ORDER[UNIT_COUNT];
extern const long long MAX_RESOURCE;
extern const long long MAX_COUNT;
extern const long long MAX_GARRISON;
extern const long long MAX_TICKS;

struct Empire {
    long long gold;
    long long food;
    long long wood;
    int buildings[BUILDING_COUNT];
    int units[UNIT_COUNT];
    long long turn;
    long long raids;
    long long wins;
    long long deserters;
};

struct Snapshot {
    long long gold;
    long long food;
    long long wood;
    int bcounts[BUILDING_COUNT];
    int ucounts[UNIT_COUNT];
    long long turn;
    long long raids;
    long long wins;
    long long deserters;
};

struct Row {
    std::string key;
    int count;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool parse_bounded(const std::string &tok, long long low, long long high,
                   long long &out);
bool parse_name(const std::string &tok, std::string &out);

int building_index(const std::string &name);
int unit_index(const std::string &name);
Empire new_empire(long long gold, long long food, long long wood);
Snapshot capture(const Empire &emp);
void restore(Empire &emp, const Snapshot &snap);
long long total_buildings(const Empire &emp);
long long total_units(const Empire &emp);
long long building_cost_gold(int index);
long long building_cost_wood(int index);
long long unit_cost_gold(int index);
long long unit_cost_food(int index);

long long attack_power(const Empire &emp);
long long defense_value(const Empire &emp);
long long upkeep_value(const Empire &emp);
int remove_units(Empire &emp, long long losses);
bool affordable_build(const Empire &emp, int index, long long count);
bool affordable_train(const Empire &emp, int index, long long count);
std::string apply_build(Empire &emp, int index, long long count);
std::string apply_train(Empire &emp, int index, long long count);
std::string apply_raid(Empire &emp, const std::string &target, long long garrison);
std::string apply_tick(Empire &emp, long long ticks);

class History {
public:
    History();
    void clear();
    int depth() const;
    void push(const Empire &emp);
    int undo(Empire &emp);
private:
    std::vector<Snapshot> frames;
};

std::vector<std::string> query_buildings(const Empire &emp);
std::vector<std::string> query_units(const Empire &emp);
std::vector<std::string> query_resources(const Empire &emp, int depth);
std::vector<std::string> query_top(const Empire &emp, long long k);
std::vector<std::string> query_range(const Empire &emp, long long low,
                                     long long high);

std::vector<Row> collect_rows(const Empire &emp);
bool row_before(const Row &lhs, const Row &rhs);
std::vector<Row> sort_rows(std::vector<Row> rows);
std::vector<Row> top_k(const Empire &emp, long long k);
Row strongest(const Empire &emp);

long long score_value(const Empire &emp);
long long ratio_percent(long long part, long long whole);
std::vector<std::string> stats_lines(const Empire &emp, int depth);

#endif
