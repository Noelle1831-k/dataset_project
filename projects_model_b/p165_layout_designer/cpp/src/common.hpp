#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadSyntax,
    BadArg,
    NotFound,
    Empty,
    IdExists,
    Range
};

struct Fault {
    Status status;
};

[[noreturn]] void fail(Status status);
std::string status_code(Status status);

struct Target {
    std::string scope;
    std::string operand;
};

struct Lexed {
    std::string command;
    Fields fields;
};

struct Element {
    std::string eid;
    std::string kind;
    i64 x = 0;
    i64 y = 0;
    i64 w = 1;
    i64 h = 1;
    i64 layer = 0;

    i64 area() const { return w * h; }
    i64 right() const { return x + w; }
    i64 bottom() const { return y + h; }
    std::string row() const;
};

using State = std::unordered_map<std::string, Element>;

Lexed decode_line(const std::string &line);
i64 parse_int(const std::string &value);
std::string parse_id(const std::string &value);
std::string parse_kind(const std::string &value);
Target parse_target(const std::string &value);
void check_keys(const Fields &fields, const std::vector<std::string> &required,
                const std::vector<std::string> &optional = {});

Element build_element(const Fields &fields);
Element update_element(const Element &element, const Fields &fields);
i64 overlap_area(const Element &left, const Element &right_item);

class Registry {
private:
    std::unordered_map<std::string, Element> items_;

public:
    void add(const Element &element);
    const Element *get(const std::string &eid) const;
    bool contains(const std::string &eid) const;
    void remove(const std::string &eid);
    std::size_t count() const;
    std::vector<Element> all() const;
    State state() const;
    void restore(const State &state);
    i64 total_area() const;
    std::pair<i64, i64> bounds() const;
};

class JournalLog {
private:
    std::vector<std::pair<std::string, State>> frames_;

public:
    explicit JournalLog(const State &initial);
    void record(const std::string &label, const State &state);
    std::size_t depth() const;
    int rollback(i64 steps, Registry &registry);
};

class OperationEngine {
private:
    Registry &registry_;
    JournalLog &journal_;

    void commit(const std::string &label);
    std::vector<Element> select(const Target &target) const;

public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string register_element(const Fields &fields);
    std::string update(const Fields &fields);
    std::string remove(const Fields &fields);
    std::string align(const Fields &fields);
    std::string rollback(const Fields &fields);
};

struct FilterPlan {
    std::string kind = "all";
    i64 minw = 0;
    i64 maxw = 9999;
    i64 minarea = 0;
    i64 maxarea = 99999999;
    i64 top = 0;
    bool has_top = false;
    std::string sort_key = "id";
};

FilterPlan decode_filter(const Fields &fields);
std::vector<Element> apply_filter(const std::vector<Element> &elements, const FilterPlan &plan);
i64 count_overlaps(const std::vector<Element> &elements);

class MetricsCalculator {
private:
    const Registry &registry_;

public:
    explicit MetricsCalculator(const Registry &registry);
    std::string item_report(const Element &element) const;
    std::string summary_report() const;
};

std::vector<std::string> render_filter(const std::vector<Element> &elements);

struct CommandResult {
    std::vector<std::string> lines;
    bool stop = false;
};

CommandResult dispatch(const std::string &command, const Fields &fields,
                       OperationEngine &engine, Registry &registry);
int run_cli(std::istream &input);

} // namespace engine
