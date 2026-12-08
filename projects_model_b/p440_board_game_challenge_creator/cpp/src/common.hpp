#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Duplicate, Limit, Range, Syntax, UnknownCmd };

std::string status_text(Status status);

struct Mission {
    std::string name;
    std::string kind;
    i64 target = 0;
};

struct Challenge {
    std::string cid;
    std::string board;
    i64 players = 0;
    i64 difficulty = 0;
    i64 resources = 0;
    std::vector<Mission> missions;
};

struct Line {
    bool ok = false;
    std::string code;
    std::string cmd;
    std::map<std::string, std::string> pairs;
};

struct Snapshot {
    i64 rev = 0;
    std::map<std::string, Challenge> items;
};

struct Journal {
    static constexpr int kMaxDepth = 200;
    std::vector<Snapshot> snaps;
    void record(const Snapshot &snapshot);
    int depth() const;
    void clear();
    Status undo(int steps, Snapshot &out);
};

struct Registry {
    std::map<std::string, Challenge> items;
    i64 rev = 0;
    Status add(const Challenge &challenge);
    Challenge *get(const std::string &cid);
    const Challenge *get(const std::string &cid) const;
    bool has(const std::string &cid) const;
    std::size_t size() const;
    std::vector<std::string> ids() const;
    std::vector<const Challenge *> all() const;
    i64 bump();
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

Line tokenize(const std::string &raw);
bool is_int_literal(const std::string &text);
bool int_field(const std::map<std::string, std::string> &pairs, const std::string &key,
               i64 low, i64 high, i64 &out, std::string &code, bool required = true);
bool word_field(const std::map<std::string, std::string> &pairs, const std::string &key,
                const std::vector<std::string> &allowed, std::string &out,
                std::string &code, bool required = true);
bool no_extra_keys(const std::map<std::string, std::string> &pairs,
                   const std::vector<std::string> &allowed);
bool pattern_id(const std::string &text, std::size_t max_len);

extern const std::vector<std::string> kBoards;
extern const std::vector<std::string> kKinds;
extern const std::vector<std::string> kTiers;

i64 mission_targets(const Challenge &challenge);
i64 mission_count(const Challenge &challenge);
Status set_config(Challenge &challenge, const std::string &key, i64 number,
                  const std::string &text);
Status attach_mission(Challenge &challenge, const std::string &name,
                      const std::string &kind, i64 target);
bool valid_state(const Challenge &challenge);

i64 score_of(const Challenge &challenge);
std::string tier_of(i64 score);
std::string alerts_of(const Challenge &challenge);
i64 mean_of(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &values);
i64 percentile_of(const std::vector<i64> &values, int percent);
std::string render_row(const Challenge &challenge, i64 score);
std::string render_summary(const std::vector<i64> &scores);

std::vector<std::string> filter_command(const Registry &registry,
                                        const std::map<std::string, std::string> &pairs);
std::vector<std::string> leaderboard_command(const Registry &registry,
                                             const std::map<std::string, std::string> &pairs);

class OperationEngine {
  public:
    Registry registry;
    Journal journal;
    std::vector<std::string> create(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> config(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> mission(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> score(const std::map<std::string, std::string> &pairs);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &pairs);
};

}  // namespace engine

#endif
