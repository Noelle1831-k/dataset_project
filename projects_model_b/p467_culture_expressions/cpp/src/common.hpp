#ifndef CULTURE_COMMON_HPP
#define CULTURE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Range, Type, Syntax, Cmd, State };

struct Args {
    std::vector<std::pair<std::string, std::string>> entries;
    bool has(const std::string& key) const;
    const std::string* get(const std::string& key) const;
};

struct Expression {
    std::string id;
    std::string title;
    std::string kind;
    std::string region;
    i64 duration = 0;
    i64 score = 0;
    bool archived = false;
};

struct Registry {
    std::unordered_map<std::string, Expression> items;
    std::size_t size() const;
    Expression* get(const std::string& id);
    const Expression* get(const std::string& id) const;
    bool contains(const std::string& id) const;
    bool add(const Expression& expr);
    bool replace(const Expression& expr);
    bool remove(const std::string& id);
    std::vector<Expression> snapshot() const;
    void restore(const std::vector<Expression>& frame);
    std::vector<Expression> ordered() const;
};

struct Journal {
    std::vector<std::vector<Expression>> frames;
    std::size_t depth() const;
    bool empty() const;
    std::size_t checkpoint() const;
    void record(const Registry& registry);
    int rollback(Registry& registry, int count);
};

Status lex_parse(const std::string& line, std::string& command, Args& args);
bool lex_unknown(const Args& args, std::initializer_list<const char*> allowed);
Status lex_int(const Args& args, const std::string& key, i64 low, i64 high,
               bool required, i64 fallback, i64& out);
Status lex_text(const Args& args, const std::string& key, std::size_t limit,
                bool required, const std::string& fallback, std::string& out);
std::string lex_code(Status status);

Status dom_build(const Args& args, Expression& expr);
Status dom_mutate(Expression& expr, const Args& args);
std::string dom_status(const Expression& expr);
std::string dom_line(const Expression& expr);

std::vector<std::string> ops_register(Registry& registry, Journal& journal, const Args& args);
std::vector<std::string> ops_update(Registry& registry, Journal& journal, const Args& args);
std::vector<std::string> ops_remove(Registry& registry, Journal& journal, const Args& args);
std::vector<std::string> ops_rollback(Registry& registry, Journal& journal, const Args& args);

std::vector<std::string> srch_filter(const Registry& registry, const Args& args);
std::vector<std::string> srch_leaderboard(const Registry& registry, const Args& args);

i64 met_median(const std::vector<i64>& sorted);
i64 met_percentile(const std::vector<i64>& sorted, int percent);
std::vector<std::string> met_report(const Registry& registry, const Args& args);
}

#endif
