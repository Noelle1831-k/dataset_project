#ifndef DUNGEON_COMMON_HPP
#define DUNGEON_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using FieldMap = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Tile {
    std::string tile_id;
    std::string kind;
    int x = 0;
    int y = 0;
    int value = 0;
    int risk = 0;
};

struct Tokenized {
    bool blank = false;
    std::string command;
    FieldMap fields;
};

class LexError {
public:
    std::string code;
    std::string field;
    LexError(std::string code_value, std::string field_value)
        : code(std::move(code_value)), field(std::move(field_value)) {}
};

class EngineError : public std::exception {
public:
    std::string line;
    explicit EngineError(std::string text) : line(std::move(text)) {}
    const char *what() const noexcept override { return line.c_str(); }
};

extern const char *const KIND_NAMES[4];

Tokenized parse_command(const std::string &line);
bool is_id(const std::string &text);
std::string require_id(const FieldMap &fields, const std::string &key);
int decode_uint(const std::string &text, const std::string &field,
                int low = 0, int high = 1000000000);

bool parse_kind(const std::string &text, std::string &kind);
Tile make_tile(const std::string &tile_id, const std::string &kind,
               int x, int y, int value, int risk);
int tile_cost(const Tile &tile);
i64 tile_score(const Tile &tile, int links);
std::string tile_label(const Tile &tile, int links);

struct RegistryState {
    int width = 0;
    int height = 0;
    int budget = 0;
    int used = 0;
    std::unordered_map<std::string, Tile> tiles;
    std::set<std::pair<std::string, std::string>> links;
};

struct RemoveResult {
    int cost = 0;
    int removed = 0;
};

class Registry {
public:
    bool active = false;
    int width = 0;
    int height = 0;
    int budget = 0;
    int used = 0;
    std::unordered_map<std::string, Tile> tiles;
    std::set<std::pair<std::string, std::string>> links;

    void reset(int width_value, int height_value, int budget_value);
    Tile *find(const std::string &tile_id);
    const Tile *find(const std::string &tile_id) const;
    int remaining() const;
    void add(const Tile &tile);
    bool has_link(const std::string &first, const std::string &second) const;
    void link(const std::string &first, const std::string &second);
    int degree(const std::string &tile_id) const;
    RemoveResult remove(const std::string &tile_id);
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
    std::vector<std::string> all_ids() const;
};

class Journal {
public:
    void clear();
    std::size_t size() const;
    void push(const Registry &registry);
    int rollback(Registry &registry, int steps);

private:
    std::deque<RegistryState> states;
};

class OperationEngine {
public:
    Registry &registry;
    Journal &journal;
    OperationEngine(Registry &registry_value, Journal &journal_value)
        : registry(registry_value), journal(journal_value) {}

    void ensure_active() const;
    std::vector<std::string> init(const FieldMap &fields);
    std::vector<std::string> place(const FieldMap &fields);
    std::vector<std::string> link(const FieldMap &fields);
    std::vector<std::string> remove(const FieldMap &fields);
    std::vector<std::string> rollback(const FieldMap &fields);
};

struct ReportStats {
    int count = 0;
    int used = 0;
    int links = 0;
    int value_total = 0;
    int risk_average = 0;
    int mean = 0;
    int median = 0;
    int p90 = 0;
    int high_risk = 0;
    int isolated = 0;
    int kind_counts[4] = {0, 0, 0, 0};
};

i64 median_value(std::vector<i64> values);
i64 nearest_rank_p90(std::vector<i64> values);
ReportStats summarize(const Registry &registry);
std::vector<std::string> render_report(const Registry &registry);
std::vector<std::string> query_tiles(const Registry &registry,
                                     const FieldMap &fields);

}  // namespace engine

#endif
