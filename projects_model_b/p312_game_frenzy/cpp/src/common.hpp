#ifndef GAME_FRENZY_COMMON_HPP
#define GAME_FRENZY_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Player {
    std::string pid;
    std::string role;
    std::string item;
    i64 base_hp = 0;
    i64 max_hp = 0;
    i64 hp = 0;
    i64 atk = 0;
    i64 defense = 0;
    i64 score = 0;
    i64 wins = 0;
    i64 losses = 0;
    i64 kos = 0;
};

struct Snapshot {
    i64 tick = 0;
    std::map<std::string, Player> players;
};

struct OpResult {
    bool ok = false;
    std::vector<std::string> lines;
    std::string error;
};

inline OpResult make_ok(const std::vector<std::string>& lines) {
    OpResult result;
    result.ok = true;
    result.lines = lines;
    return result;
}

inline OpResult make_error(const std::string& error) {
    OpResult result;
    result.ok = false;
    result.error = error;
    return result;
}

std::vector<std::string> tokenize(const std::string& line);
std::string normalize_command(const std::string& token);
bool valid_id(const std::string& value);
bool parse_kv(const std::vector<std::string>& tokens,
              std::map<std::string, std::string>& args, std::string& error);
bool parse_i64(const std::string& text, i64 low, i64 high, i64& value,
              std::string& error);
bool check_keys(const std::map<std::string, std::string>& args,
                const std::vector<std::string>& required,
                const std::vector<std::string>& allowed,
                std::string& error);

bool role_exists(const std::string& role);
bool gear_exists(const std::string& item);
bool build_player(const std::string& pid, const std::string& role,
                  Player& player, std::string& error);
bool apply_gear(Player& player, const std::string& item, std::string& error);
bool is_alive(const Player& player);
i64 strike_damage(const Player& attacker, const Player& target);

class Registry {
public:
    void reset();
    bool add(const Player& player, std::string& error);
    const Player* find(const std::string& pid) const;
    Player* find(const std::string& pid);
    std::size_t count() const;
    std::size_t alive_count() const;
    i64 total_kos() const;
    std::vector<Player> ordered() const;
    Snapshot snapshot() const;
    void restore(const Snapshot& snapshot);
    i64 tick() const;
    void advance(i64 amount);

private:
    std::map<std::string, Player> players_;
    i64 tick_ = 0;
};

class Journal {
public:
    void clear();
    void push(const Snapshot& snapshot);
    bool undo(i64 amount, Snapshot& restored, std::string& error);
    std::size_t depth() const;

private:
    std::vector<Snapshot> frames_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    OpResult init(const std::map<std::string, std::string>& args);
    OpResult register_fighter(
        const std::map<std::string, std::string>& args);
    OpResult equip(const std::map<std::string, std::string>& args);
    OpResult strike(const std::map<std::string, std::string>& args);
    OpResult step(const std::map<std::string, std::string>& args);
    OpResult rollback(const std::map<std::string, std::string>& args);

private:
    void frame();
    Registry& registry_;
    Journal& journal_;
};

std::vector<Player> filter_players(
    const std::vector<Player>& players, bool has_role,
    const std::string& role, const std::string& status, bool has_min_score,
    i64 min_score, bool has_min_hp, i64 min_hp, bool has_max_hp, i64 max_hp);
std::vector<Player> sort_players(const std::vector<Player>& players,
                                 const std::string& mode);
std::vector<Player> top_k(const std::vector<Player>& players, i64 limit,
                          const std::string& mode);
std::vector<Player> leaderboard(const std::vector<Player>& players,
                                i64 limit);

struct Metrics {
    i64 mean_score = 0;
    i64 median_score = 0;
    i64 p90_score = 0;
    i64 top_score = 0;
};

Metrics evaluate_metrics(const std::vector<Player>& players);
std::string render_player(const Player& player);
std::string render_row(std::size_t index, const Player& player);
std::string render_rank(std::size_t index, const Player& player);

OpResult build_report(Registry& registry,
                      const std::map<std::string, std::string>& args);
OpResult route(OperationEngine& engine, Registry& registry,
               const std::string& command,
               const std::map<std::string, std::string>& args);
int run_cli();

}  // namespace engine

#endif
