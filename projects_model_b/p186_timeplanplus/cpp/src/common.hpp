#ifndef ENGINEP186_COMMON_HPP
#define ENGINEP186_COMMON_HPP

#include <cstddef>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace engine {

using Pairs = std::map<std::string, std::string>;

enum class Status { OPEN, DONE };
enum class HabitAction { CHECK, SKIP };

inline constexpr int kMaxSlotsCapacity = 32;
inline constexpr int kMaxSlotStart = 1439;
inline constexpr int kDayMinutes = 1440;
inline constexpr int kMaxSlotMinutes = 240;

struct Task {
    std::string id;
    std::string title;
    int priority = 0;
    int estimate = 0;
    int deadline = 0;
    long long done = 0;

    Status status() const;
    int ratio_bp() const;
};

struct Habit {
    std::string id;
    int target = 0;
    long long checks = 0;
    long long streak = 0;
    long long best = 0;

    void record(HabitAction action);
};

struct Slot {
    std::string task_id;
    int start = 0;
    int minutes = 0;

    int end() const;
};

struct Registry {
    std::map<std::string, Task> tasks;
    std::map<std::string, Habit> habits;
    std::vector<Slot> slots;

    void add_task(const Task& task);
    Task* get_task(const std::string& task_id);
    void remove_task(const std::string& task_id);
    Slot* overlap(int start, int end);
    void add_slot(const Slot& slot);
    Habit* habit(const std::string& habit_id);
    std::size_t task_count() const;
};

struct RegistrySnapshot {
    std::map<std::string, Task> tasks;
    std::map<std::string, Habit> habits;
    std::vector<Slot> slots;
};

class JournalLog {
public:
    void record(const Registry& registry);
    std::size_t depth() const;
    bool undo(Registry& registry, int steps);

private:
    std::vector<RegistrySnapshot> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);

    std::vector<std::string> task(const Pairs& pairs);
    std::vector<std::string> slot(const Pairs& pairs);
    std::vector<std::string> progress(const Pairs& pairs);
    std::vector<std::string> habit(const Pairs& pairs);
    std::vector<std::string> rollback(const Pairs& pairs);

private:
    Registry& registry_;
    JournalLog& journal_;
};

const char* status_name(Status status);
Task make_task(const std::string& id, const std::string& title,
               int priority, int estimate, int deadline);
Slot make_slot(const std::string& task_id, int start, int minutes);

bool tokenize(const std::string& text, Pairs& out);
std::optional<int> parse_bounded_int(const std::string& raw, int low, int high);
bool valid_id(const std::string& raw);
bool valid_title(const std::string& raw);
bool contains_key(const Pairs& pairs, const std::string& key);
bool has_keys(const Pairs& pairs,
              std::initializer_list<std::string_view> required,
              std::initializer_list<std::string_view> allowed);

std::vector<std::string> query(const Registry& registry, const Pairs& pairs);
std::string report(const Registry& registry);

}  // namespace engine

#endif
