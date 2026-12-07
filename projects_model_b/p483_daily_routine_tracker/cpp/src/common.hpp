#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

inline constexpr int SLOTS = 28;
inline constexpr int DAYS_PER_CYCLE = 7;
inline constexpr int MAX_ROUTINES = 64;
inline constexpr int MAX_SNAPSHOTS = 64;
inline constexpr const char *METRIC_NAMES[] = {"score", "minutes", "adherence", "streak"};

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
};

struct Routine {
    std::string id;
    std::string name;
    i64 target = 0;
    i64 priority = 0;
    i64 days_mask = 0;
    std::array<i64, SLOTS> logs;
    Routine();
};

struct Snapshot {
    i64 version = 0;
    std::vector<Routine> routines;
};

struct Metrics {
    std::string id;
    std::string name;
    std::string days;
    std::string status;
    i64 target = 0;
    i64 priority = 0;
    i64 logged = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 met = 0;
    i64 scheduled = 0;
    i64 adherence = 0;
    i64 streak = 0;
    i64 score = 0;
};

struct OpResult {
    bool ok = false;
    std::string code;
    std::string id;
    i64 version = 0;
};

class Registry {
public:
    Routine *find(const std::string &id);
    bool contains(const std::string &id) const;
    void add(const Routine &routine);
    bool remove(const std::string &id);
    i64 bump_version();
    i64 version() const;
    std::size_t count() const;
    const std::vector<Routine> &routines() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
private:
    std::vector<Routine> routines_;
    std::unordered_map<std::string, std::size_t> index_;
    i64 version_ = 0;
};

class JournalLog {
public:
    void record(const Registry &registry);
    bool rollback(Registry &registry, i64 &restored_version);
    std::size_t depth() const;
private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    OpResult register_routine(const std::string &id, const std::string &name,
                              i64 target, i64 priority, i64 days_mask);
    OpResult log_slot(const std::string &id, i64 slot, i64 minutes);
    OpResult update_routine(const std::string &id, bool has_target, i64 target,
                            bool has_priority, i64 priority,
                            bool has_days, i64 days_mask);
    OpResult remove_routine(const std::string &id);
    OpResult rollback();
private:
    Registry &registry_;
    JournalLog &journal_;
};

Routine make_routine(const std::string &id, const std::string &name,
                     i64 target, i64 priority, i64 days_mask);
bool is_scheduled(i64 days_mask, int slot);
i64 scheduled_count(i64 days_mask);
std::string days_label(i64 days_mask);
std::string status_for(i64 logged, i64 adherence);

std::vector<std::string> tokenize_line(const std::string &line);
std::map<std::string, std::string> decode_arguments(const std::vector<std::string> &tokens);
i64 parse_integer(const std::string &raw, i64 low, i64 high);
std::string parse_identifier(const std::string &raw);
std::string parse_name(const std::string &raw);
i64 parse_days(const std::string &raw);
void require_keys(const std::map<std::string, std::string> &args,
                  std::initializer_list<const char *> keys);
void reject_unknown(const std::map<std::string, std::string> &args,
                    std::initializer_list<const char *> allowed);

Metrics evaluate_metrics(const Routine &routine);
i64 metric_value(const Metrics &metrics, const std::string &metric);
std::string format_report(const Metrics &metrics);
std::string format_board_header(const std::string &metric, std::size_t count);
std::string format_rank(std::size_t rank, const Metrics &metrics,
                        const std::string &metric);

std::vector<Metrics> eligible_metrics(const std::vector<Routine> &routines,
                                      const std::string &metric, i64 minimum,
                                      bool has_priority, i64 priority);
std::vector<Metrics> build_leaderboard(const std::vector<Routine> &routines,
                                       const std::string &metric, i64 limit,
                                       bool has_priority, i64 priority,
                                       i64 minimum);

} // namespace engine

#endif
