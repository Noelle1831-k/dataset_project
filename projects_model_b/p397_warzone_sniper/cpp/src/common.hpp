#ifndef SNIPER_COMMON_HPP
#define SNIPER_COMMON_HPP

#include <cstdint>
#include <deque>
#include <initializer_list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class TargetState { Active = 0, Eliminated = 1 };
enum class MissionState { Active = 0, Failed = 1, Completed = 2 };

struct Arg {
    std::string key;
    std::string value;
};
struct LexLine {
    std::string command;
    std::vector<Arg> args;
};

bool lex_parse_line(const std::string &raw, LexLine *out);
i64 lex_parse_integer(const std::string &text);
const std::string *lex_find(const LexLine &line, const std::string &key);
i64 lex_require_int(const LexLine &line, const std::string &key, i64 low, i64 high);
i64 lex_optional_int(const LexLine &line, const std::string &key, i64 low, i64 high, i64 fallback);
std::string lex_require_text(const LexLine &line, const std::string &key, std::size_t limit);
std::string lex_optional_text(const LexLine &line, const std::string &key,
                            const std::string &fallback, std::size_t limit);
void lex_ensure_keys(const LexLine &line, std::initializer_list<const char *> allowed);
void lex_require_no_args(const LexLine &line);

struct Target {
    std::string ident;
    i64 distance = 0;
    i64 threat = 0;
    i64 priority = 0;
    i64 armor = 0;
    i64 hp = 0;
    i64 shots = 0;
    i64 best = 0;
    TargetState state = TargetState::Active;

    bool active() const { return state == TargetState::Active; }
};

struct Mission {
    bool initialized = false;
    i64 difficulty = 2;
    i64 wind = 0;
    i64 visibility = 80;
    i64 ammo = 30;
    i64 seed = 0;
    i64 shots = 0;
    i64 hits = 0;
    i64 misses = 0;
    i64 kills = 0;
    i64 score = 0;
    i64 exposure = 0;
    MissionState state = MissionState::Active;
};

bool domain_valid_ident(const std::string &text);
i64 domain_max_hp(i64 armor);
Target domain_build_target(const std::string &ident, i64 distance, i64 threat,
                           i64 priority, i64 armor);
i64 domain_ident_checksum(const std::string &ident);
std::string domain_target_label(TargetState state);
std::string domain_mission_label(MissionState state);
Mission domain_make_mission();

class Registry {
public:
    void clear();
    void add(const Target &target);
    Target *find(const std::string &ident);
    Target &require(const std::string &ident);
    i64 active_count() const;
    i64 total() const;
    i64 added() const;
    i64 eliminated() const;
    void mark_eliminated();
    const std::unordered_map<std::string, Target> &items() const;
    std::unordered_map<std::string, Target> snapshot() const;
    void restore(const std::unordered_map<std::string, Target> &items,
                 i64 added, i64 eliminated);

private:
    std::unordered_map<std::string, Target> items_;
    i64 added_ = 0;
    i64 eliminated_ = 0;
};

struct Snapshot {
    std::string label;
    Mission mission;
    std::unordered_map<std::string, Target> items;
    i64 added = 0;
    i64 eliminated = 0;
};

class Journal {
public:
    void clear();
    void record(const std::string &label, const Mission &mission, const Registry &registry);
    Snapshot undo();
    i64 depth() const;

private:
    std::deque<Snapshot> entries_;
};

class Engine {
public:
    Mission mission;
    Registry registry;
    Journal journal;

    std::string initialize(const LexLine &line);
    std::string add_target(const LexLine &line);
    std::string engage(const LexLine &line);
    std::string undo(const LexLine &line);
    std::string report() const;

private:
    i64 compute_accuracy(const Target &target, i64 aim) const;
    i64 compute_dispersion(const Target &target) const;
};

std::string metrics_render_row(const std::string &prefix, const Target &target);
std::string metrics_summarize(const Registry &registry);
std::vector<std::string> search_execute(const Registry &registry, const LexLine &line);

}  // namespace engine

#endif
