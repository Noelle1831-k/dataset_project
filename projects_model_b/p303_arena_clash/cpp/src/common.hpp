#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <array>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace engine {

enum class Status {
    Active,
    Down
};

constexpr int kMaxDamage = 50;
constexpr std::array<std::string_view, 4> kSortModes = {
    "score", "wins", "damage", "id"
};

struct Counters {
    int total_registered = 0;
    int total_removed = 0;
    int total_strikes = 0;
    int total_damage = 0;
    int knockouts = 0;
};

struct Player {
    std::string hero;
    std::string team;
    int attack = 0;
    int defense = 0;
    int max_hp = 0;
    std::string pid;
    int hp = 0;
    Status status = Status::Active;
    int wins = 0;
    int losses = 0;
    int damage = 0;

    int score() const;
    Player clone() const;
};

Player build_player(const std::string& pid, const std::string& hero,
                    const std::string& team, int attack, int defense);

class Registry {
public:
    std::vector<Player> players;

    Player* find(const std::string& pid);
    const Player* find(const std::string& pid) const;
    bool add(Player player);
    bool remove(const std::string& pid);
    std::vector<Player> snapshot() const;
    void restore(const std::vector<Player>& saved);
    int active_count() const;
    int down_count() const;
};

struct Snapshot {
    std::vector<Player> players;
    Counters counters;
    std::size_t log_len = 0;
};

class JournalLog {
public:
    void record(const std::string& message);
    void push(const std::vector<Player>& players, const Counters& counters);
    std::optional<Snapshot> rewind(int steps);
    std::size_t history_size() const;

private:
    std::vector<std::string> events_;
    std::vector<Snapshot> snapshots_;
};

struct OperationResult {
    bool ok = false;
    std::string message;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    Counters counters;
    std::string mode = "team";
    int limit = 8;

    OperationResult init(const std::string& new_mode, int new_limit);
    OperationResult register_player(const std::string& pid,
                                    const std::string& hero,
                                    const std::string& team,
                                    int attack,
                                    int defense);
    OperationResult strike(const std::string& attacker,
                           const std::string& target,
                           int power);
    OperationResult remove_player(const std::string& pid);
    OperationResult rollback(int steps);

private:
    void save();
};

using Arguments = std::vector<std::pair<std::string, std::string>>;

struct TokenizedLine {
    std::string command;
    Arguments arguments;
    std::string error;
};

struct ParsedInt {
    std::optional<int> value;
    std::string error;
};

struct ParsedChoice {
    std::optional<std::string> value;
    std::string error;
};

TokenizedLine tokenize(std::string line);
std::optional<std::string> check_keys(
    const Arguments& args,
    std::initializer_list<std::string_view> required,
    std::initializer_list<std::string_view> optional = {});
ParsedInt parse_int(std::string_view raw, int low, int high);
ParsedChoice parse_choice(std::string_view raw,
                          std::initializer_list<std::string_view> choices);
bool valid_slug(std::string_view raw, std::size_t maximum = 16);
const std::string* find_argument(const Arguments& args, std::string_view key);
std::string argument_or(const Arguments& args, std::string_view key,
                        const std::string& fallback);

bool matches(const Player& player, const std::string& team,
             const std::string& status);
bool sort_key_less(const Player& left, const Player& right,
                   const std::string& mode);
std::vector<const Player*> rank_players(const std::vector<Player>& players,
                                        const std::string& team,
                                        const std::string& status,
                                        const std::string& mode, int limit);

struct Summary {
    int mean_hp = 0;
    int median_hp = 0;
    int top_score = 0;
};

Summary summarize(const std::vector<Player>& players);
std::string render_stats(const OperationEngine& engine);
std::vector<std::string> render_rank(const std::vector<const Player*>& players,
                                     const std::string& mode);

}  // namespace engine

#endif
