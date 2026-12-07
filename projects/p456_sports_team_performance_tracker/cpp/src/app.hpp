#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const int MAX_TEAMS = 256;
const int MAX_GAMES = 4096;
const int MAX_HISTORY = 4096;
const int STAT_MAX = 10000;
const int POSS_MAX = 10000;
const long long PARSE_LIMIT = 100000000;

struct Team {
    std::string tid;
    std::string name;
    bool active;
};

struct Game {
    std::string gid;
    std::string tid;
    int goals;
    int assists;
    int shots;
    int poss;
    bool active;
};

struct Store {
    std::vector<Team> teams;
    std::vector<Game> games;
    int team_count;
    int game_count;
    Store();
    Team *find_team(const std::string &tid);
    Game *find_game(const std::string &gid);
    bool add_team(const std::string &tid, const std::string &name);
    bool add_game(const std::string &gid, const std::string &tid, int goals, int assists, int shots, int poss);
    bool remove_game(const std::string &gid);
    bool remove_team(const std::string &tid);
    std::vector<Game *> games_of(const std::string &tid);
};

struct HistoryEntry {
    std::string kind;
    std::string tid;
    std::string gid;
    int goals;
    int assists;
    int shots;
    int poss;
};

struct History {
    std::vector<HistoryEntry> records;
    History();
    void record(const HistoryEntry &entry);
    std::string undo(Store &st);
};

struct Stats {
    int games;
    int goals;
    int assists;
    int shots;
    int mean_poss;
    int rating;
    std::string best;
};

struct RankRow {
    std::string tid;
    int rating;
    int goals;
    int mean_poss;
};

bool parse_int(const std::string &text, long long &value);
bool valid_id(const std::string &text);
bool valid_name(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool parse_command(const std::string &line, std::string &verb, std::vector<std::string> &args);

std::string apply_team(Store &st, History &hist, const std::vector<std::string> &args);
std::string apply_game(Store &st, History &hist, const std::vector<std::string> &args);
std::string apply_update(Store &st, History &hist, const std::vector<std::string> &args);
std::string apply_del(Store &st, History &hist, const std::vector<std::string> &args);
std::string check_stats(const std::vector<std::string> &args, std::size_t start, int values[4]);

std::vector<Game *> sort_by_gid(std::vector<Game *> games);
std::vector<std::string> list_games(Store &st, const std::vector<std::string> &args);

Stats aggregate(Store &st, const std::string &tid);
std::string stats_line(const std::string &tid, const Stats &stats);
std::string compare_verdict(const Stats &left, const Stats &right);
std::vector<std::string> cmd_stats(Store &st, const std::vector<std::string> &args);

bool compare_rows(const RankRow &left, const RankRow &right);
void insert_row(std::vector<RankRow> &rows, const RankRow &row);
std::vector<RankRow> build_rows(Store &st);
std::vector<std::string> rank_teams(Store &st, int limit);
std::vector<std::string> cmd_rank(Store &st, const std::vector<std::string> &args);

#endif
