#ifndef THREAT_COMMON_HPP
#define THREAT_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 kAlertRisk = 900;

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(const std::string &code) : std::runtime_error(code) {}
};
[[noreturn]] void fail(const std::string &code);

std::vector<std::string> tokenize(const std::string &line);
std::map<std::string, std::string> split_fields(const std::vector<std::string> &tokens);
i64 parse_int(const std::string &text, i64 low, i64 high);
std::string parse_id(const std::string &text);

struct Comparison {
    std::string key;
    std::string op;
    std::string value;
};
Comparison comparison(const std::string &token);

struct Threat {
    std::string id;
    i64 severity = 0;
    i64 confidence = 0;
    std::string source;
    std::string category;
    std::string status = "open";
    i64 risk() const;
};
Threat make_threat(const std::map<std::string, std::string> &fields);
void apply_field(Threat &threat, const std::string &key, const std::string &value);
bool same_threat(const Threat &left, const Threat &right);

class Registry {
public:
    const Threat *get(const std::string &id) const;
    void add(const Threat &threat);
    void put(const Threat &threat);
    void remove(const std::string &id);
    std::vector<Threat> all() const;
    std::size_t count() const;
private:
    std::unordered_map<std::string, Threat> items_;
};

struct JournalEntry {
    std::string kind;
    std::optional<Threat> before;
    std::optional<Threat> after;
};
class Journal {
public:
    void record(const std::string &kind, const Threat *before, const Threat *after);
    std::vector<JournalEntry> rewind(std::size_t steps);
    std::size_t count() const;
private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    Registry registry;
    Journal journal;
    std::vector<std::string> add(const std::map<std::string, std::string> &fields);
    std::vector<std::string> update(const std::map<std::string, std::string> &fields);
    std::vector<std::string> remove(const std::map<std::string, std::string> &fields);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &fields);
};

struct FilterSpec {
    std::vector<Comparison> predicates;
    std::string sort = "id";
    std::string order = "asc";
    int limit = -1;
};
FilterSpec parse_filter(const std::vector<std::string> &tokens);
std::vector<Threat> filter_rows(const Registry &registry, const std::vector<std::string> &tokens);
i64 rank_value(const Threat &threat, const std::string &key);

struct Board {
    std::vector<Threat> rows;
    std::string metric;
};
Board leaderboard(const Registry &registry, const std::map<std::string, std::string> &fields);

std::string render_threat(const Threat &threat);
std::string render_report(const Registry &registry, const Journal &journal);
std::string render_rank(std::size_t position, const Threat &threat, i64 score);
int run(std::istream &input);
}
#endif
