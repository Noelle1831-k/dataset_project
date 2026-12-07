#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Hero {
    std::string id;
    std::string name;
    long long power;
    long long energy;
    long long wins;
    long long losses;
    long long score;
    long long streak;
    bool active;
};

struct Store {
    std::vector<Hero> heroes;
    long long epoch;
};

struct History {
    std::vector<std::vector<Hero>> stack;
};

struct ParseResult {
    long long value;
    std::string code;

    bool ok() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_token(const std::string &text);
bool parse_int(const std::string &text, long long &value);
ParseResult parse_bounded(const std::string &text, long long low, long long high);
std::string format_error(const std::string &code);

Hero make_hero(const std::string &id, const std::string &name,
               long long power, long long energy);
Store make_store();
void reset_store(Store &store);
std::vector<Hero> snapshot_store(const Store &store);
void restore_store(Store &store, const std::vector<Hero> &saved);
Hero *get_hero(Store &store, const std::string &id);
bool add_hero(Store &store, const Hero &hero);
std::vector<Hero *> active_heroes(Store &store);
int hero_count(const Store &store);

void history_clear(History &history);
int history_depth(const History &history);
void history_record(History &history, const Store &store);
int history_undo(History &history, Store &store, int steps);

std::string add_command(Store &store, History &history,
                        const std::vector<std::string> &tokens);
std::string train_command(Store &store, History &history,
                          const std::vector<std::string> &tokens);
std::string fight_command(Store &store, History &history,
                          const std::vector<std::string> &tokens);

std::string hero_report(Store &store, const std::vector<std::string> &tokens);
std::string range_report(Store &store, const std::vector<std::string> &tokens);
std::string find_by_name(Store &store, const std::vector<std::string> &tokens);

bool compare_heroes(const Hero *left, const Hero *right);
std::vector<Hero *> ranked_heroes(Store &store);
std::string top_report(Store &store, const std::vector<std::string> &tokens);
Hero *best_hero(Store &store);

int active_count(Store &store);
long long score_total(Store &store);
std::string stats_report(Store &store);

std::string report_command(Store &store, const std::vector<std::string> &tokens);
std::string undo_command(Store &store, History &history,
                         const std::vector<std::string> &tokens);
std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens);
int run();

#endif
