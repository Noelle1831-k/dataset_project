#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Params = std::unordered_map<std::string, std::string>;

struct CommandLine {
    std::string verb;
    Params params;
};

enum class Status { Ok, BadArg, NotFound, Empty };

class CommandError : public std::runtime_error {
public:
    explicit CommandError(const std::string &code);
    std::string code;
};

CommandLine tokenize(const std::string &line);
bool has_key(const Params &params, const std::string &key);
void require_keys(const Params &params, const std::vector<std::string> &allowed,
                  const std::vector<std::string> &required = {});
std::string text_arg(const Params &params, const std::string &key);
std::string lower_arg(const Params &params, const std::string &key);
std::string id_arg(const Params &params, const std::string &key = "id");
int int_arg(const Params &params, const std::string &key);
int int_arg(const Params &params, const std::string &key, int fallback);
int bounded_int(const Params &params, const std::string &key, int minimum, int maximum);
int bounded_int(const Params &params, const std::string &key, int minimum, int maximum,
                int fallback);

struct ScaleEntity {
    std::string id;
    int root = 0;
    std::string scale;
    int tempo = 100;
    i64 shift = 0;
};

int parse_root(const std::string &token);
std::string root_name(int pitch);
const std::vector<int> &intervals(const std::string &scale);
std::vector<int> notes_for(int root, const std::string &scale);
ScaleEntity build_entity(const std::string &id, int root, const std::string &scale, int tempo);
ScaleEntity transpose_entity(const ScaleEntity &entity, int semitones);
std::vector<int> entity_notes(const ScaleEntity &entity);
int entity_span(const ScaleEntity &entity);
i64 entity_score(const ScaleEntity &entity);
bool validate_entity(const ScaleEntity &entity);

using Snapshot = std::unordered_map<std::string, ScaleEntity>;

class Registry {
    Snapshot items_;
    std::unordered_map<std::string, std::set<std::string>> scales_;
    void link(const ScaleEntity &entity);
    void unlink(const ScaleEntity &entity);
public:
    void add(const ScaleEntity &entity);
    void replace(const ScaleEntity &entity);
    ScaleEntity remove(const std::string &id);
    const ScaleEntity *get(const std::string &id) const;
    ScaleEntity require(const std::string &id) const;
    std::vector<ScaleEntity> all_entities() const;
    std::vector<ScaleEntity> by_scale(const std::string &scale) const;
    std::size_t count() const;
    std::map<std::string, int> scale_counts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

class JournalLog {
    std::vector<Snapshot> checkpoints_;
public:
    void record(const Snapshot &snapshot);
    std::size_t size() const;
    Snapshot restore_last();
    void peek_steps(int steps) const;
    void discard_all();
};

struct OperationResult {
    std::string action;
    ScaleEntity entity;
    int by = 0;
    int remaining = 0;
    int steps = 0;
    int entity_count = 0;
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    OperationResult create(const Params &params);
    OperationResult transpose(const Params &params);
    OperationResult remove(const Params &params);
    OperationResult rollback(const Params &params);
};

struct RankResult {
    std::vector<ScaleEntity> matches;
    std::vector<ScaleEntity> top;
    int limit = 5;
};

std::vector<ScaleEntity> filter_entities(const Registry &registry, const Params &params);
RankResult rank_entities(const Registry &registry, const Params &params);

struct Stats {
    int count = 0;
    int mean = 0;
    int median = 0;
    int p90 = 0;
    int outliers = 0;
};

Stats summarize(const std::vector<ScaleEntity> &entities);
std::vector<std::string> render_operation(const OperationResult &result);
std::vector<std::string> render_filter(const std::vector<ScaleEntity> &entities);
std::vector<std::string> render_leaderboard(const RankResult &ranked);
std::vector<std::string> render_inspect(const ScaleEntity &entity);
} // namespace engine
