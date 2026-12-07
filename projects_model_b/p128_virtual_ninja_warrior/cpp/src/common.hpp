#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { ACTIVE, DOWN };
enum class FilterMode { ANY, ACTIVE, DOWN };
enum class MutationKind { ADD, SET, DELETE };

struct Ninja {
    std::string ident;
    std::string name;
    i64 hp = 0;
    i64 stamina = 0;
    i64 stealth = 0;
    i64 score = 0;
    i64 missions = 0;
    Status status = Status::ACTIVE;
};

struct ProtocolError {
    std::string code;
};

// Lexer API
std::vector<std::string> tokenize(const std::string& line);
i64 parse_int(const std::string& token, i64 low, i64 high);
std::string parse_ident(const std::string& token, std::size_t maximum);
FilterMode parse_status(const std::string& token);

// Domain API
Status status_for(i64 hp);
std::string status_text(Status status);
std::string tier_for(i64 score);
int tier_rank(i64 score);
Ninja make_ninja(const std::string& ident, const std::string& name,
                 i64 hp, i64 stamina, i64 stealth);
Ninja clone_ninja(const Ninja& ninja);

// Registry API
class Registry {
public:
    bool add(const Ninja& ninja);
    Ninja* get(const std::string& ident);
    const Ninja* get(const std::string& ident) const;
    void put(const Ninja& ninja);
    bool remove(const std::string& ident);
    std::vector<Ninja> all() const;
    std::pair<i64, i64> counts() const;
    std::size_t size() const;

private:
    std::map<std::string, Ninja> items_;
};

// Journal API
class Journal {
public:
    void record(MutationKind kind, const std::string& ident,
                const Ninja* previous = nullptr);
    std::size_t depth() const;
    i64 rollback(i64 steps, Registry& registry);

private:
    struct Entry {
        MutationKind kind;
        std::string ident;
        std::optional<Ninja> previous;
    };
    std::vector<Entry> entries_;
};

// Operation API
class OperationEngine {
public:
    std::vector<std::string> register_ninja(const std::vector<std::string>& args);
    std::vector<std::string> update(const std::vector<std::string>& args);
    std::vector<std::string> remove(const std::vector<std::string>& args);
    std::vector<std::string> move(const std::vector<std::string>& args);
    std::vector<std::string> rollback(const std::vector<std::string>& args);

    Registry registry;
    Journal journal;
};

// Search API
std::vector<std::string> filter_roster(const Registry& registry, i64 minimum,
                                       FilterMode wanted);
std::vector<std::string> leaderboard(const Registry& registry, i64 limit);

// Metrics API
i64 percentile90(const std::vector<i64>& sorted_scores);
std::string summarize(const Registry& registry);

// CLI API
std::pair<std::vector<std::string>, bool> dispatch(OperationEngine& engine,
                                                   const std::string& line);
int run();

}  // namespace engine

#endif
