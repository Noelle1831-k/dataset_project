#ifndef BREACHALERT_COMMON_HPP
#define BREACHALERT_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

extern const std::vector<std::string> CATEGORIES;
extern const std::vector<std::string> STATUSES;
extern const std::string STATUS_OPEN;
extern const std::string STATUS_TRIAGED;
extern const std::string STATUS_RESOLVED;
extern const std::string STATUS_SUPPRESSED;

struct Finding {
    std::string ident;
    std::string asset;
    std::string category;
    i64 severity{0};
    i64 confidence{0};
    std::string status;
    i64 score{0};
    i64 alert{0};
    i64 seq{0};
};

struct FilterPredicate {
    std::string key;
    std::string op;
    std::string text;
    i64 numeric{0};
};

struct OpResult {
    bool ok{false};
    std::string command;
    std::string error;
    Finding finding;
    i64 steps{0};
};

struct RegistryState {
    i64 next_seq{1};
    i64 alert_count{0};
    std::unordered_map<std::string, Finding> items;
};

class Registry {
public:
    const Finding *get(const std::string &ident) const;
    Finding *get(const std::string &ident);
    bool add(Finding finding);
    void replace(const Finding &finding, i64 old_alert);
    bool remove(const std::string &ident);
    std::vector<Finding> sorted_items() const;
    std::map<std::string, i64> status_counts() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
    std::vector<i64> all_scores() const;
    std::size_t size() const;
    i64 alert_count() const;

private:
    std::unordered_map<std::string, Finding> items_;
    i64 next_seq_{1};
    i64 alert_count_{0};
};

class JournalLog {
public:
    void record(const Registry &registry);
    std::size_t size() const;
    bool rollback(Registry &registry, i64 steps);
    void clear();

private:
    std::vector<RegistryState> entries_;
};

class Operations {
public:
    OpResult reg(const std::vector<std::string> &parts);
    OpResult update(const std::vector<std::string> &parts);
    OpResult remove(const std::vector<std::string> &parts);
    OpResult rollback(const std::vector<std::string> &parts);
    Registry &registry();
    const Registry &registry() const;
    JournalLog &journal();

private:
    Registry registry_;
    JournalLog journal_;
};

std::vector<std::string> tokenize(const std::string &line);
std::optional<i64> parse_int(const std::string &text);
bool is_alnum_token(const std::string &text, std::size_t maximum);
std::optional<std::pair<std::string, std::string>> parse_assignment(
    const std::string &token);
std::optional<FilterPredicate> parse_filter(const std::string &token);

i64 compute_score(i64 severity, i64 confidence);
i64 alert_active(i64 severity, i64 confidence);
bool valid_category(const std::string &category);
bool valid_status(const std::string &status);
bool valid_transition(const std::string &old_status,
                      const std::string &new_status);
Finding build_finding(const std::string &ident, const std::string &asset,
                      const std::string &category, i64 severity,
                      i64 confidence);

bool parse_filters(const std::vector<std::string> &tokens,
                   std::vector<FilterPredicate> &predicates,
                   std::string &error);
bool matches(const Finding &finding,
             const std::vector<FilterPredicate> &predicates);
std::vector<Finding> filter_findings(
    const Registry &registry, const std::vector<FilterPredicate> &predicates);
std::vector<Finding> leaderboard(const Registry &registry, i64 top);

i64 mean_value(const std::vector<i64> &values);
i64 median_value(const std::vector<i64> &values);
i64 percentile90(const std::vector<i64> &values);
std::vector<std::string> report_lines(const Registry &registry);
std::string finding_row(const Finding &finding);

}  // namespace engine

#endif
