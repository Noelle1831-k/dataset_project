#pragma once
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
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
using Fields = std::unordered_map<std::string, std::string>;
using Words = std::initializer_list<const char *>;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Bounds, Syntax, Unknown };
struct EngineError { Status code; };

struct Element {
    std::string id, kind, style, label;
    i64 x, y, w, h, layer;
};

struct Grid {
    i64 cols = 8, rows = 6, cell = 100, gap = 0;
};

std::string status_code(Status status);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_word(const std::string &text, const std::string &label);
bool parse_line(const std::string &line, std::string &command, Fields &fields);
void require_fields(const Fields &fields, Words allowed, Words required = {});

Element build_element(const Fields &fields);
Element update_element(const Element &entry, const Fields &fields);
Grid build_grid(const Fields &fields);
i64 area_of(const Element &entry);
void validate_rect(i64 x, i64 y, i64 w, i64 h, i64 layer);

class Registry {
public:
    bool has(const std::string &id) const;
    void add(const Element &entry);
    const Element &get(const std::string &id) const;
    void replace(const Element &entry);
    Element remove(const std::string &id);
    std::vector<Element> all() const;
    std::vector<Element> snapshot() const;
    void restore(const std::vector<Element> &records);
    i64 count() const;
    std::map<std::string, i64> kind_counts() const;
    std::map<i64, i64> layer_counts() const;
private:
    std::unordered_map<std::string, Element> items_;
};

class Journal {
public:
    void record(const Registry &registry);
    std::pair<i64, i64> rollback(Registry &registry, i64 steps);
    i64 depth() const;
private:
    std::deque<std::vector<Element>> snapshots_;
};

i64 parse_rollback(const Fields &fields);

class OperationEngine {
public:
    Registry registry;
    Journal journal;
    Grid grid;
    std::string add(const Fields &fields);
    std::string update(const Fields &fields);
    std::string remove(const Fields &fields);
    std::pair<i64, i64> rollback(const Fields &fields);
    Grid set_grid(const Fields &fields);
};

std::vector<Element> query(const Registry &registry, const Fields &fields);
std::string format_element(const Element &entry);
std::vector<std::string> compute_stats(const Registry &registry, const Grid &grid);
std::string format_rollback(i64 applied, i64 depth);
void require_stat_fields(const Fields &fields);
int run();
}
