#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Band { Pass, Warn, Gap };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

constexpr i64 DOM_MAX_LINES = 10000000;
constexpr std::size_t LEX_MAX_ID = 64;
constexpr std::size_t LEX_MAX_TOKEN = 220;

struct CoverageUnit {
    std::string id;
    std::string path;
    i64 total = 0;
    i64 covered = 0;
    i64 threshold = 0;
    i64 bps = 0;
    Band band = Band::Gap;
};

struct FilterSpec {
    i64 low = 0;
    i64 high = 10000;
    std::optional<std::string> band;
};

struct ReportData {
    std::size_t count = 0;
    std::size_t gaps = 0;
    i64 total = 0;
    i64 covered = 0;
    i64 overall = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    CoverageUnit best;
    CoverageUnit worst;
};

std::vector<std::string> lex_split(const std::string &line);
bool lex_is_ident(const std::string &token);
i64 lex_integer(const std::string &token);
i64 lex_positive(const std::string &token);
i64 lex_nonnegative(const std::string &token);
std::pair<std::string, std::string> lex_key_value(const std::string &token);
std::string lex_path(const std::string &token);

i64 dom_coverage_bps(i64 total, i64 covered);
Band dom_band(i64 bps, i64 threshold);
std::string dom_band_text(Band band);
std::optional<Band> dom_parse_band(const std::string &text);
CoverageUnit dom_build(const std::string &id, const std::string &path, i64 total,
                       i64 covered, i64 threshold);
std::string dom_line(const CoverageUnit &unit);
std::string dom_upper(std::string value);

class Registry {
public:
    bool contains(const std::string &id) const;
    const CoverageUnit &get(const std::string &id) const;
    void add(const CoverageUnit &unit);
    void replace(const CoverageUnit &unit);
    void remove(const std::string &id);
    std::vector<CoverageUnit> list() const;
    std::size_t size() const;
    std::pair<i64, i64> totals() const;
    std::unordered_map<std::string, CoverageUnit> snapshot() const;
    void restore(const std::unordered_map<std::string, CoverageUnit> &state);

private:
    std::unordered_map<std::string, CoverageUnit> units_;
};

bool registry_has(const Registry &registry, const std::string &id);
const CoverageUnit &registry_lookup(const Registry &registry, const std::string &id);
bool registry_insert(Registry &registry, const CoverageUnit &unit);
bool registry_update(Registry &registry, const CoverageUnit &unit);
bool registry_erase(Registry &registry, const std::string &id);
std::vector<CoverageUnit> registry_entries(const Registry &registry);

class JournalLog {
public:
    void record(const Registry &registry);
    std::size_t depth() const;
    std::size_t rollback(Registry &registry, i64 steps);

private:
    std::deque<std::unordered_map<std::string, CoverageUnit>> snapshots_;
};

void journal_append(JournalLog &journal, const Registry &registry);
std::size_t journal_history_depth(const JournalLog &journal);
std::size_t journal_rewind(JournalLog &journal, Registry &registry, i64 steps);

std::vector<CoverageUnit> srch_filter(const std::vector<CoverageUnit> &units,
                                      const FilterSpec &spec);
std::vector<CoverageUnit> srch_top_k(const std::vector<CoverageUnit> &units, i64 count);
std::pair<i64, std::string> srch_rank_key(const CoverageUnit &unit);

i64 met_median(const std::vector<i64> &values);
i64 met_percentile(const std::vector<i64> &values, i64 percent);
std::optional<ReportData> met_summarize(const std::vector<CoverageUnit> &units);
std::vector<std::string> met_report(const std::vector<CoverageUnit> &units);

struct OperationResult {
    std::vector<std::string> lines;
    bool stop = false;
};

class OperationEngine {
public:
    explicit OperationEngine();
    OperationResult execute(const std::vector<std::string> &tokens);

private:
    std::vector<std::string> handle_register(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_update(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_remove(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_inspect(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_filter(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_leaderboard(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_report(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_rollback(const std::vector<std::string> &tokens);
    void arity(const std::vector<std::string> &tokens, std::size_t expected) const;

    Registry registry_;
    JournalLog journal_;
};

} // namespace engine
