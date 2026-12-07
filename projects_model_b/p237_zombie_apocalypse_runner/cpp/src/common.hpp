#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    DuplicateId,
    NotActive,
    NoSupplies,
    RollbackRange,
    Syntax,
    UnknownCommand,
    UnknownKey,
    MissingArg
};

const char *code_of(Status status);

struct Args {
    std::string runner;
    std::string archetype;
    std::string status;
    i64 pace = 0;
    i64 health = 0;
    i64 n = 0;
    i64 units = 0;
    i64 zombies = 0;
    i64 steps = 0;
    i64 min_dist = 0;
    i64 min_score = 0;
    i64 top = 0;
    bool has_class = false;
    bool has_status = false;
    bool has_min_dist = false;
    bool has_min_score = false;
    bool has_top = false;
};

struct Decoded {
    bool ok = false;
    std::string command;
    Args args;
    Status code = Status::Ok;
};

Decoded decode_command(const std::string &line);

const std::vector<std::string> &classes();
const std::vector<std::string> &statuses();

struct ClassProfile {
    i64 pace;
    i64 evade;
    i64 weapon;
    i64 supply;
};

const ClassProfile &profile_of(const std::string &archetype);

const i64 SAFE_DISTANCE = 240;
const i64 HEALTH_CAP = 100;
const i64 STAMINA_CAP = 64;
const i64 SUPPLY_CAP = 999;

struct Runner {
    std::string rid;
    std::string archetype;
    i64 pace = 0;
    i64 health = 0;
    i64 stamina = 0;
    i64 supplies = 0;
    i64 distance = 0;
    i64 kills = 0;
    std::string status = "ACTIVE";
    i64 score = 0;
};

i64 score_of(const Runner &runner);
void refresh_runner(Runner &runner);
Runner build_runner(const std::string &rid, const std::string &archetype, i64 pace, i64 health);
Runner clone_runner(const Runner &runner);
bool is_active(const Runner &runner);

struct Snapshot {
    i64 tick = 0;
    std::vector<Runner> runners;
};

struct StatusCounts {
    size_t active = 0;
    size_t downed = 0;
    size_t extracted = 0;
};

class Registry {
  public:
    void add(const Runner &runner);
    Runner *get(const std::string &rid);
    const Runner *get(const std::string &rid) const;
    std::vector<Runner> &items();
    const std::vector<Runner> &items() const;
    size_t count() const;
    StatusCounts status_counts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

    i64 tick = 0;

  private:
    std::vector<Runner> items_;
    std::unordered_map<std::string, size_t> index_;
};

struct JournalEntry {
    std::string label;
    Snapshot snapshot;
};

class Journal {
  public:
    static const size_t LIMIT = 32;

    void record(const std::string &label, const Snapshot &snapshot);
    size_t depth() const;
    bool can_rollback(i64 steps) const;
    bool rollback(i64 steps, Snapshot &state);

  private:
    std::deque<JournalEntry> entries_;
};

class Engine {
  public:
    Engine(Registry &registry, Journal &journal);

    Status deploy(const std::string &rid, const std::string &archetype, i64 pace, i64 health,
                  std::string &line);
    Status tick(i64 n, std::string &line);
    Status restock(const std::string &rid, i64 units, std::string &line);
    Status engage(const std::string &rid, i64 zombies, std::string &line);
    Status rollback(i64 steps, std::string &line);

  private:
    void advance(Runner &runner, i64 tick_no);
    Registry &registry_;
    Journal &journal_;
};

std::vector<const Runner *> filter_runners(const std::vector<Runner> &runners, const Args &args);
std::vector<const Runner *> leaderboard(const std::vector<Runner> &runners, i64 top);

struct Summary {
    i64 total = 0;
    i64 active = 0;
    i64 downed = 0;
    i64 extracted = 0;
    i64 distance_total = 0;
    i64 distance_avg = 0;
    i64 distance_median = 0;
    i64 distance_p90 = 0;
    i64 kills_total = 0;
    i64 supplies_total = 0;
    i64 score_total = 0;
    i64 best_score = 0;
};

Summary summarize(const std::vector<Runner> &runners);
std::vector<std::string> render_report(const Summary &summary,
                                      const std::vector<const Runner *> &board);
std::vector<std::string> render_filter(const std::vector<const Runner *> &hits);
std::string render_inspect(const Runner &runner);

}  // namespace engine

#endif
