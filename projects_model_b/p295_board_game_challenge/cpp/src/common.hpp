#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, State, Energy, Limit };

inline const std::vector<std::string> DIFFICULTIES = {"easy", "normal", "hard"};
inline const std::vector<std::string> STATUSES = {"active", "completed", "failed"};
inline const std::vector<std::string> INIT_KEYS =
    {"id", "difficulty", "size", "energy", "limit", "target"};
inline const std::vector<std::string> QUERY_KEYS =
    {"difficulty", "status", "min", "max", "sort", "order", "top"};

struct Challenge {
    std::string cid;
    std::string difficulty;
    int size = 4;
    int energy = 0;
    int initial_energy = 0;
    int limit = 1;
    int target = 1;
    int score = 0;
    int moves = 0;
    std::string status = "active";
};

struct Snapshot {
    int score = 0;
    int moves = 0;
    int energy = 0;
    std::string status = "active";
};

struct InitValues {
    std::string cid;
    std::string difficulty;
    int size = 0;
    int energy = 0;
    int limit = 0;
    int target = 0;
};

struct Criteria {
    std::string difficulty = "all";
    std::string status = "all";
    i64 min_score = 0;
    i64 max_score = 1000000;
    std::string sort = "weighted";
    std::string order = "desc";
    int top = 20;
};

class Registry {
public:
    bool add(const Challenge &challenge);
    Challenge *get(const std::string &cid);
    const Challenge *get(const std::string &cid) const;
    bool contains(const std::string &cid) const;
    std::vector<Challenge> all() const;
    int total() const;
    int count_status(const std::string &status) const;
private:
    std::unordered_map<std::string, Challenge> items_;
    std::vector<std::string> order_;
};

class Journal {
public:
    void record(const std::string &cid, const Snapshot &snapshot);
    bool rollback(const std::string &cid, Snapshot &out);
    int depth(const std::string &cid) const;
    bool has_history(const std::string &cid) const;
    void discard(const std::string &cid);
private:
    std::unordered_map<std::string, std::vector<Snapshot>> history_;
    std::unordered_map<std::string, int> depths_;
};

std::vector<std::string> tokenize(const std::string &line);
bool decode_fields(const std::vector<std::string> &tokens,
                   const std::vector<std::string> &allowed,
                   std::unordered_map<std::string, std::string> &fields);
bool decode_int(const std::string &text, i64 low, i64 high, i64 &out);
bool decode_id(const std::string &text, std::string &out);
bool decode_choice(const std::string &text, const std::vector<std::string> &choices, std::string &out);
bool require_fields(const std::unordered_map<std::string, std::string> &fields,
                    const std::vector<std::string> &keys);

bool build_challenge(const InitValues &values, Challenge &out);
int weight_of(const Challenge &challenge);
int weighted_of(const Challenge &challenge);
int progress_of(const Challenge &challenge);
Snapshot snapshot_of(const Challenge &challenge);
void restore_challenge(Challenge &challenge, const Snapshot &snapshot);
int stars_for(const Challenge &challenge);
bool is_finished(const Challenge &challenge);

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Status init(const std::unordered_map<std::string, std::string> &fields, Challenge *&out);
    Status move(const std::unordered_map<std::string, std::string> &fields, Challenge *&out);
    Status undo(const std::unordered_map<std::string, std::string> &fields, Challenge *&out);
    Registry &registry();
private:
    Registry &registry_;
    Journal &journal_;
};

bool build_criteria(const std::unordered_map<std::string, std::string> &fields, Criteria &out);
bool predicate(const Challenge &challenge, const Criteria &criteria);
std::vector<Challenge> run_query(const std::vector<Challenge> &items, const Criteria &criteria);

std::string score_line(const Challenge &challenge);
std::vector<std::string> query_lines(const std::vector<Challenge> &rows);
std::string stats_line(const Registry &registry);

std::string status_code(Status status);
std::string uppercase(std::string value);
}  // namespace engine
