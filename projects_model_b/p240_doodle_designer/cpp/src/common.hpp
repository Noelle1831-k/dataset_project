#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MAX_DIM = 256;
constexpr i64 MAX_BRUSH = 31;
constexpr i64 MAX_Z = 9999;
constexpr i64 MAX_LAYERS = 64;
constexpr const char *STATUS_ACTIVE = "active";

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError {
    std::string code;
    explicit EngineError(std::string value) : code(std::move(value)) {}
};

struct Layer {
    std::string layer_id;
    i64 width = 0;
    i64 height = 0;
    i64 z = 0;
    i64 strokes = 0;
    i64 erases = 0;
    i64 coverage = 0;
    std::string status = STATUS_ACTIVE;
};

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> fields;
};

struct JournalEntry {
    std::string action;
    std::string layer_id;
    bool has_before = false;
    Layer before;
};

struct Totals {
    i64 strokes = 0;
    i64 erases = 0;
    i64 coverage = 0;
};

struct FilterOptions {
    i64 minimum = 0;
    i64 maximum = 1000000000;
    bool has_z = false;
    i64 z = 0;
    bool has_id = false;
    std::string layer_id;
    std::string sort_key = "id";
    bool descending = false;
    i64 limit = 50;
};

struct Stats {
    i64 layers = 0;
    i64 strokes = 0;
    i64 erases = 0;
    i64 coverage = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 maximum = 0;
};

bool parse_line(const std::string &line, ParsedLine &out);
void require_fields(const std::map<std::string, std::string> &fields,
                    const std::vector<std::string> &keys);
i64 int_field(const std::map<std::string, std::string> &fields, const std::string &key,
              i64 low, i64 high);
std::string text_field(const std::map<std::string, std::string> &fields, const std::string &key);
void reject_extra(const std::map<std::string, std::string> &fields,
                  const std::vector<std::string> &allowed);

bool valid_id(const std::string &value);
Layer make_layer(const std::string &layer_id, i64 width, i64 height, i64 z);
Layer clone_layer(const Layer &layer);
i64 clip_area(i64 x, i64 y, i64 width, i64 height, i64 size);
i64 ink_from_area(i64 area, i64 opacity);

class Registry {
public:
    Layer *get(const std::string &layer_id);
    const Layer *get(const std::string &layer_id) const;
    bool has(const std::string &layer_id) const;
    bool add(const Layer &layer);
    void remove(const std::string &layer_id);
    void restore(const Layer &layer);
    i64 count() const;
    i64 next_z() const;
    Totals totals() const;
    const std::unordered_map<std::string, Layer> &all() const;

private:
    std::unordered_map<std::string, Layer> layers_;
};

class Journal {
public:
    void record(const std::string &action, const std::string &layer_id, const Layer *before);
    i64 depth() const;
    i64 rollback(Registry &registry, i64 steps);

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}
    std::string create(const std::string &layer_id, i64 width, i64 height);
    std::string stroke(const std::string &layer_id, i64 x, i64 y, i64 size, i64 opacity);
    std::string erase(const std::string &layer_id, i64 x, i64 y, i64 size);
    std::string reorder(const std::string &layer_id, i64 z);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Layer> filter_layers(const Registry &registry, const FilterOptions &options);
std::vector<Layer> leaderboard(const Registry &registry, i64 top_count);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry) : registry_(registry) {}
    Stats compute() const;
    std::vector<std::string> render(i64 top_count) const;

private:
    const Registry &registry_;
};

}  // namespace engine
