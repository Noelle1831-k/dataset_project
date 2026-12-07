#ifndef FINANCIAL_COMMON_HPP
#define FINANCIAL_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 kMaxAmount = 1000000000000LL;
constexpr i64 kMaxRetention = 36500;
constexpr i64 kMaxSecurity = 5;

enum class DocState { Active, Due, Expired };

struct Document {
    std::string doc_id;
    std::string category;
    i64 amount = 0;
    i64 retention = 0;
    i64 security = 0;
    i64 version = 1;
};

struct CategoryTotal {
    std::string name;
    i64 count = 0;
    i64 amount = 0;
};

struct Stats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 max = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
std::optional<i64> lex_uint(const std::string &token, i64 limit);
bool lex_id(const std::string &token);
bool lex_category(const std::string &token);
std::optional<i64> lex_amount(const std::string &token);
std::optional<i64> lex_retention(const std::string &token);
std::optional<i64> lex_security(const std::string &token);
std::optional<i64> lex_steps(const std::string &token);
std::optional<i64> lex_day(const std::string &token);
std::optional<i64> lex_topk(const std::string &token);
std::optional<i64> lex_limit(const std::string &token);

std::optional<Document> dom_build(const std::string &id, const std::string &category,
                                  i64 amount, i64 retention, i64 security);
std::optional<Document> dom_revise(const Document &doc, i64 amount,
                                  i64 retention, i64 security);
DocState dom_state(const Document &doc, i64 day);
Document dom_clone(const Document &doc);

class Registry {
public:
    bool contains(const std::string &id) const;
    const Document *find(const std::string &id) const;
    bool insert(const Document &doc);
    bool replace(const Document &doc);
    bool erase(const std::string &id);
    i64 count() const;
    std::vector<Document> records() const;
    std::map<std::string, Document> snapshot() const;
    void restore(const std::map<std::string, Document> &state);
private:
    std::map<std::string, Document> docs_;
};

class JournalLog {
public:
    i64 depth() const;
    void record(const Registry &registry);
    i64 rollback(Registry &registry, i64 steps);
private:
    std::deque<std::map<std::string, Document>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> reg(std::vector<std::string> args);
    std::vector<std::string> update(std::vector<std::string> args);
    std::vector<std::string> remove(std::vector<std::string> args);
    std::vector<std::string> rollback(std::vector<std::string> args);
private:
    Registry &registry_;
    JournalLog &journal_;
};

bool srch_sort_key(const std::string &mode);
std::vector<Document> srch_filter(const std::vector<Document> &records,
                                  const std::string &category, i64 minimum,
                                  i64 maximum, i64 security, const std::string &mode,
                                  i64 limit);
std::vector<CategoryTotal> srch_totals(const std::vector<Document> &records, i64 day);
std::vector<CategoryTotal> srch_top(const std::vector<Document> &records, i64 day, i64 top_k);

Stats met_stats(std::vector<i64> values);
std::string met_document(const Document &doc);
std::string met_row(const Document &doc);
std::vector<std::string> met_report(i64 day, const std::vector<Document> &records, i64 top_k);

std::vector<std::string> app_filter(Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> app_inspect(Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> app_report(Registry &registry, const std::vector<std::string> &args);
int app_run();
}

#endif
