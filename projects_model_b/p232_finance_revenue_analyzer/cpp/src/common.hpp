#ifndef REVENUE_COMMON_HPP
#define REVENUE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MAX_MONEY = 1000000000LL;
constexpr i64 FILTER_MAX = MAX_MONEY * 1000LL;

enum class Status { Ok, Syntax, Arg, Range, Duplicate, NotFound, State, Empty };

struct CliError {
    Status status;
    explicit CliError(Status value) : status(value) {}
};

struct Command {
    std::string name;
    std::map<std::string, std::string> args;
};

struct Source {
    std::string id;
    std::string name;
    std::string category;
    i64 target = 0;
    i64 revenue = 0;
};

class Registry {
public:
    void add(const Source& source);
    Source* get(const std::string& id);
    bool remove(const std::string& id);
    std::vector<Source> values() const;
    std::size_t count() const;
    std::vector<Source> snapshot() const;
    void restore(const std::vector<Source>& saved);
private:
    std::vector<Source> items_;
};

class Journal {
public:
    void remember(const Registry& registry, const std::string& label);
    bool rollback(Registry& registry, std::size_t& remaining);
    std::size_t depth() const;
private:
    std::vector<std::vector<Source>> snapshots_;
    std::vector<std::string> labels_;
};

Command lex_parse(const std::string& line);
void lex_check(const std::map<std::string, std::string>& args,
               const std::vector<std::string>& allowed,
               const std::vector<std::string>& required);
i64 lex_int(const std::string& text, i64 low, i64 high);

Source dom_build(const std::string& id, const std::string& name,
                 const std::string& category, i64 target);
Source dom_clone(const Source& source);
i64 dom_attainment(const Source& source);
bool dom_over_target(const Source& source);

std::vector<Source> srch_filter(const std::vector<Source>& sources,
                                const std::string& category, bool use_category,
                                i64 low, i64 high);
std::vector<Source> srch_top(const std::vector<Source>& sources, std::size_t limit);
void srch_sort(std::vector<Source>& rows);

std::vector<std::string> met_render_filter(const std::vector<Source>& rows);
std::vector<std::string> met_render_report(const std::vector<Source>& sources);

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry);
    std::vector<std::string> execute(const Command& command);
private:
    std::vector<std::string> reg_register(const Command& command);
    std::vector<std::string> reg_book(const Command& command);
    std::vector<std::string> reg_adjust(const Command& command);
    std::vector<std::string> reg_remove(const Command& command);
    std::vector<std::string> reg_filter(const Command& command);
    std::vector<std::string> reg_rollback(const Command& command);
    Source& reg_get(const std::string& id);
    Registry& registry_;
    Journal journal_;
};

const char* status_code(Status status);
}

#endif
