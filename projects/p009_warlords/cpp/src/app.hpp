#ifndef WARLORDS_APP_HPP
#define WARLORDS_APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>

struct Province {
    int id;
    std::string name;
    std::string owner;
    std::string terrain;
    int troops;
    int gold;
};

struct World {
    std::vector<Province> provinces;
};

struct CommandResult {
    bool ok;
    std::string data;
};

struct QueryResult {
    bool ok;
    std::vector<std::string> lines;
};

struct Stats {
    int count;
    int troops;
    int gold;
    int mean;
    int median;
    int maximum;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool is_ident(const std::string &text);
bool parse_bounded(const std::string &text, int low, int high, int &value);
bool is_terrain(const std::string &text);
bool parse_positive(const std::string &text, int &value);
bool parse_amount(const std::string &text, int &value);
}

namespace store {
const int MAX_PROVINCES = 256;
World new_world();
void clear_world(World &world);
World copy_world(const World &world);
int find_index(const World &world, int province_id);
Province *get_province(World &world, int province_id);
int province_count(const World &world);
void add_record(World &world, int province_id, const std::string &name,
                const std::string &owner, const std::string &terrain,
                int troops, int gold);
int terrain_capacity(const std::string &terrain);
int terrain_defense(const std::string &terrain);
int terrain_attack(const std::string &terrain);
int score_bonus(const std::string &terrain);
}

namespace history {
const int MAX_HISTORY = 512;
void record(const World &world);
void clear_history();
int depth();
CommandResult undo_command(World &world, const std::vector<std::string> &tokens);
}

namespace mutations {
CommandResult add_command(World &world, const std::vector<std::string> &tokens);
CommandResult build_command(World &world, const std::vector<std::string> &tokens);
CommandResult raid_command(World &world, const std::vector<std::string> &tokens);
}

namespace query {
std::vector<Province *> filter_provinces(World &world, const std::string &owner,
                                        bool has_owner, const std::string &terrain,
                                        bool has_terrain);
std::string format_province(const Province &province);
QueryResult query_command(World &world, const std::vector<std::string> &tokens);
int count_by_owner(World &world, const std::string &owner);
Province *strongest_owned(World &world, const std::string &owner);
}

namespace ranking {
int score(const Province &province);
std::vector<Province *> rank_provinces(World &world, int limit,
                                      const std::string &owner, bool has_owner);
QueryResult rank_command(World &world, const std::vector<std::string> &tokens);
}

namespace analytics {
Stats collect_stats(World &world, const std::string &owner, bool has_owner);
std::string stats_line(World &world, const std::string &owner, bool has_owner);
int power_total(World &world, const std::string &owner, bool has_owner);
}

std::vector<std::string> dispatch(World &world,
                                  const std::vector<std::string> &tokens);
int run_stream();

#endif
