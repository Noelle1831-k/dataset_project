#ifndef PASSWORD_PROTECTOR_COMMON_HPP
#define PASSWORD_PROTECTOR_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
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

struct CliError {
    std::string code;
};

[[noreturn]] inline void fail(const std::string& code) {
    throw CliError{code};
}

struct Tokens {
    std::string command;
    std::map<std::string, std::string> values;

    bool has(const std::string& key) const {
        return values.find(key) != values.end();
    }
};

bool is_int_text(const std::string& text);
i64 parse_int(const std::string& text, i64 low, i64 high);
Tokens tokenize_line(const std::string& line);
void require_keys(const Tokens& tokens,
                  const std::vector<std::string>& required,
                  const std::vector<std::string>& optional = {});
i64 int_field(const Tokens& tokens, const std::string& key, i64 low, i64 high);

extern const std::string WEAK;
extern const std::string FAIR;
extern const std::string STRONG;
extern const std::string EXPIRED;
extern const i64 MAX_LENGTH;
extern const i64 MAX_AGE;

struct Record {
    std::string ident;
    std::string service;
    i64 upper = 0;
    i64 lower = 0;
    i64 digits = 0;
    i64 symbols = 0;
    i64 age = 0;
    i64 score = 0;
    std::string status;
    i64 version = 1;
    bool active = true;
};

bool valid_label(const std::string& text, std::size_t limit);
i64 strength_score(i64 length, i64 upper, i64 lower, i64 digits,
                   i64 symbols, i64 age);
std::string derive_status(i64 score, i64 age);
Record build_record(const std::string& ident, const std::string& service,
                    i64 upper, i64 lower, i64 digits, i64 symbols, i64 age,
                    i64 version = 1);
bool policy_ok(const Record& record);

class Registry {
public:
    Record* get_any(const std::string& ident);
    Record& get_active(const std::string& ident);
    bool has_active(const std::string& ident) const;
    void put(const Record& record);
    void erase(const std::string& ident);
    std::vector<Record> active_rows() const;
    i64 active_count() const;
    i64 service_count() const;

private:
    std::map<std::string, Record> rows_;
};

class JournalLog {
public:
    void capture(const std::string& kind, const std::string& ident,
                 const Record* previous);
    std::size_t size() const;
    i64 rollback(Registry& registry, i64 steps);

private:
    struct Entry {
        std::string kind;
        std::string ident;
        bool had_previous = false;
        Record previous;
    };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::vector<std::string> handle_register(const Tokens& tokens);
    std::vector<std::string> handle_update(const Tokens& tokens);
    std::vector<std::string> handle_remove(const Tokens& tokens);
    std::vector<std::string> handle_rollback(const Tokens& tokens);

private:
    Registry& registry_;
    JournalLog& journal_;
};

std::string format_record(const Record& row);
std::string format_rank(i64 rank, const Record& row);
i64 median_value(const std::vector<i64>& values);
i64 percentile_nearest(const std::vector<i64>& values, i64 percent);

struct AuditReport {
    i64 total = 0;
    i64 strong = 0;
    i64 fair = 0;
    i64 weak = 0;
    i64 expired = 0;
    i64 at_risk = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 services = 0;
};

AuditReport compute_report(const Registry& registry);
std::vector<std::string> render_report(const Registry& registry);

class SearchTools {
public:
    explicit SearchTools(Registry& registry);
    std::vector<std::string> filter(const Tokens& tokens);
    std::vector<std::string> leaderboard(const Tokens& tokens);

private:
    Registry& registry_;
};

}  // namespace engine

#endif
