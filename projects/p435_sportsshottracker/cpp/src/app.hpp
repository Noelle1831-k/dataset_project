#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct ShotInput {
    std::string id;
    std::string player;
    int type;
    int distance;
    int made;
};

struct Shot {
    std::string id;
    std::string player;
    int type;
    int distance;
    int made;
    int seq;
};

struct Store {
    std::vector<Shot> shots;
    int next_seq;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    Shot old;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct PlayerAgg {
    std::string player;
    int attempts;
    int made;
    int points;
    int acc_bp;
};

struct ShotStats {
    int attempts;
    int made;
    int points;
    int distance_sum;
    int acc_bp;
    int avg_dist_x100;
    int streak;
    int zones[4][2];
};

std::vector<std::string> parser_tokenize(const std::string& line);
bool parser_parse_uint(const std::string& token, int low, int high, int& value);
bool parser_valid_name(const std::string& token);
int parser_parse_type(const std::string& token);
int parser_parse_status(const std::string& token);
int parser_parse_metric(const std::string& token);
bool parser_parse_shot(const std::vector<std::string>& tokens, ShotInput& out);

void store_init(Store& store);
const Shot* store_find(const Store& store, const std::string& id);
Shot* store_find_mut(Store& store, const std::string& id);
bool store_insert(Store& store, const Shot& shot);
bool store_remove(Store& store, const std::string& id);
void store_restore(Store& store, const Shot& shot);
std::vector<Shot> store_active(const Store& store);
int store_next_sequence(Store& store);
std::string type_name(int type);
int points_for_type(int type);
int zone_index(int distance);

std::string mutation_add(Store& store, History& history, const ShotInput& values);
std::string mutation_update(Store& store, History& history, const ShotInput& values);
std::string mutation_delete(Store& store, History& history, const std::string& id);

void history_init(History& history);
void history_record(History& history, const std::string& kind, const std::string& id, const Shot& old);
bool history_pop(History& history, HistoryEntry& out);
bool history_undo(Store& store, History& history, HistoryEntry& out);

std::vector<Shot*> query_select(Store& store, const std::string& player, int status);
std::size_t query_list(Store& store, const std::string& player, int status);

std::vector<PlayerAgg> analytics_collect(const std::vector<Shot>& shots);
ShotStats analytics_stats(const std::vector<Shot>& shots);
bool analytics_scope_stats(const Store& store, const std::string& scope, ShotStats& out);
void analytics_print(const std::string& scope, const ShotStats& stats);

std::size_t ranking_print(Store& store, int metric, int top_n);

#endif
