#ifndef COMMON_HPP
#define COMMON_HPP
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
    std::string detail;
};

struct Game {
    std::string id;
    std::string name;
    int min_players = 1;
    int max_players = 1;
    int minutes = 5;
    int complexity = 1;
    int rating = 0;
    std::vector<std::string> themes;
};

struct Preferences {
    int players = 1;
    int minutes = 5;
    int complexity = 1;
    std::vector<std::string> themes;
    int top = 5;
};

struct ParsedLine {
    bool present = false;
    std::string command;
    std::map<std::string, std::string> args;
};

inline const std::vector<std::string> GAME_KEYS{
    "id", "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"};
inline const std::vector<std::string> PATCH_KEYS{
    "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"};

ParsedLine parse_line(const std::string& raw);
void ensure_allowed(const std::map<std::string, std::string>& args, const std::vector<std::string>& allowed);
void ensure_required(const std::map<std::string, std::string>& args, const std::vector<std::string>& required);
i64 decode_int(const std::map<std::string, std::string>& args, const std::string& key,
               bool required = false, i64 fallback = 0);

Game validate_game(const Game& game);
Game build_game(const std::map<std::string, std::string>& args);
Game apply_patch(const Game& game, const std::map<std::string, std::string>& args);
Preferences build_preferences(const std::map<std::string, std::string>& args);

struct ScoredGame {
    Game game;
    int score;
};

struct CatalogStats {
    std::size_t total = 0;
    std::size_t theme_count = 0;
    int avg_min_players = 0;
    int avg_max_players = 0;
    int avg_minutes = 0;
    int median_minutes = 0;
    int avg_complexity_x100 = 0;
    int avg_rating_x100 = 0;
    int max_complexity = 0;
};

class GameRegistry {
public:
    std::size_t total() const;
    bool contains(const std::string& id) const;
    void add(const Game& game);
    Game get(const std::string& id) const;
    void replace(const Game& game);
    Game remove(const std::string& id);
    std::vector<Game> all() const;
    void restore(const std::vector<Game>& games);
    std::size_t theme_count() const;
    int max_complexity() const;

private:
    std::map<std::string, Game> games_;
};

struct RollbackResult {
    std::size_t remaining = 0;
    bool has_pref = false;
    Preferences pref;
};

class JournalLog {
public:
    std::size_t available() const;
    void capture(const std::vector<Game>& games, bool has_pref, const Preferences& pref);
    RollbackResult rollback(i64 steps, GameRegistry& registry);

private:
    struct Snapshot {
        std::vector<Game> games;
        bool has_pref = false;
        Preferences pref;
    };
    std::vector<Snapshot> entries_;
};

struct UpdateOutcome {
    Game game;
    int changed = 0;
};

struct RollbackOutcome {
    i64 steps = 0;
    std::size_t remaining = 0;
    bool has_pref = false;
    Preferences pref;
};

class OperationEngine {
public:
    Game register_game(const std::map<std::string, std::string>& args);
    UpdateOutcome update(const std::map<std::string, std::string>& args);
    Game remove(const std::map<std::string, std::string>& args);
    Preferences set_preferences(const std::map<std::string, std::string>& args);
    int recommend_top(const std::map<std::string, std::string>& args) const;
    RollbackOutcome rollback(const std::map<std::string, std::string>& args);
    GameRegistry& registry();
    const GameRegistry& registry() const;
    bool has_pref() const;
    const Preferences& pref() const;

private:
    void capture();
    GameRegistry registry_;
    JournalLog journal_;
    bool has_pref_ = false;
    Preferences pref_;
};

bool eligible(const Game& game, const Preferences& pref);
int theme_affinity(const Game& game, const Preferences& pref);
int score_game(const Game& game, const Preferences& pref);
std::vector<ScoredGame> rank_games(const std::vector<Game>& games, const Preferences& pref, int top);

CatalogStats collect_stats(const std::vector<Game>& games);
std::string render_stats(const CatalogStats& stats);
std::string render_themes(const std::vector<std::string>& themes);
std::string render_pref(const Preferences& pref);
std::string render_game(int rank, const Game& game, int score);
}
#endif
