#ifndef VISUALIZER_COMMON_HPP
#define VISUALIZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;
using Pairs = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError : std::runtime_error {
    std::string code;
    explicit ProtocolError(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

std::string lower_text(const std::string &value);
std::string upper_text(const std::string &value);
std::vector<std::string> tokenize(const std::string &raw);
bool parse_int(const std::string &text, i64 &value);
bool parse_range(const std::string &text, i64 lower, i64 upper, i64 &value);
Pairs parse_pairs(const std::vector<std::string> &tokens,
                  const std::set<std::string> &allowed);

struct Concept {
    std::string concept_id;
    std::string field_name;
    i64 difficulty = 0;
    i64 depth = 0;
    std::string title;
    i64 seq = 0;
    i64 score() const { return 150 + depth * 30 + (100 - difficulty) * 2; }
};

std::string normalize_id(const std::string &raw);
std::string normalize_title(const std::string &raw);
std::string normalize_field(const std::string &raw);
i64 decode_difficulty(const std::string &raw);
i64 decode_depth(const std::string &raw);
Concept make_concept(const std::string &raw_id, const std::string &raw_field,
                     const std::string &raw_difficulty,
                     const std::string &raw_depth,
                     const std::string &raw_title, i64 seq);
Concept with_updates(const Concept &concept, const Pairs &pairs);

class Registry {
public:
    i64 allocate_seq();
    std::size_t count() const;
    bool contains(const std::string &concept_id) const;
    void add(const Concept &concept);
    void put(const Concept &concept);
    bool get(const std::string &concept_id, Concept &out) const;
    const Concept *find(const std::string &concept_id) const;
    bool remove(const std::string &concept_id, Concept &removed);
    std::vector<Concept> all_items() const;
    std::size_t field_count() const;
    std::vector<Concept> snapshot() const;

private:
    std::vector<Concept> items_;
    std::unordered_map<std::string, std::size_t> index_;
    i64 next_seq_ = 0;
    void rebuild_index();
};

struct JournalEntry {
    std::string kind;
    std::string concept_id;
    bool has_before = false;
    Concept before;
};

class Journal {
public:
    void record(const std::string &kind, const std::string &concept_id,
                const Concept *before);
    std::size_t size() const;
    bool is_empty() const;
    bool pop_last(JournalEntry &entry);
    void clear();
    std::vector<std::string> kinds() const;

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal)
        : registry_(registry), journal_(journal) {}
    Concept register_concept(const std::vector<std::string> &tokens);
    Concept update(const std::vector<std::string> &tokens);
    Concept remove(const std::vector<std::string> &tokens);
    i64 rollback(const std::vector<std::string> &tokens);

private:
    Registry &registry_;
    Journal &journal_;
};

struct FilterCriteria {
    std::string id;
    std::string field;
    i64 min_depth = 1;
    i64 max_depth = 8;
    i64 min_difficulty = 1;
    i64 max_difficulty = 100;
    std::string sort = "score";
    i64 limit = 20;
};

struct FilterResult {
    std::size_t total = 0;
    std::vector<Concept> visible;
};

FilterCriteria build_criteria(const std::vector<std::string> &tokens);
FilterResult filter_concepts(const Registry &registry,
                             const std::vector<std::string> &tokens);
std::vector<Concept> leaderboard(const Registry &registry,
                                 const std::vector<std::string> &tokens);

struct ReportSummary {
    std::size_t count = 0;
    std::size_t fields = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
};

ReportSummary score_summary(const std::vector<i64> &scores);
ReportSummary build_report(const Registry &registry);
std::string format_concept(const Concept &concept);
std::string format_report(const ReportSummary &summary);

}  // namespace engine

#endif
