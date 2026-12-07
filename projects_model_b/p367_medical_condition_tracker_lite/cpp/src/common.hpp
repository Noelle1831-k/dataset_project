#ifndef MEDICAL_TRACKER_COMMON_HPP
#define MEDICAL_TRACKER_COMMON_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int kMaxSymptoms = 64;
constexpr int kMaxJournal = 900;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct ParsedLine {
    std::vector<std::string> tokens;
    std::string command;
    bool empty() const { return tokens.empty(); }
};

struct Symptom {
    std::string name;
    i64 severity = 0;
    i64 minutes = 0;
};

struct Condition {
    std::string id;
    std::string name;
    i64 severity = 0;
    i64 duration = 0;
    i64 updates = 0;
    std::vector<Symptom> symptoms;
};

struct Totals {
    i64 count = 0;
    i64 logs = 0;
    i64 minutes = 0;
    i64 severity_sum = 0;
    i64 high = 0;
    i64 moderate = 0;
    i64 low = 0;
};

struct JournalEntry {
    std::string operation;
    std::string id;
    bool before_valid = false;
    Condition before;
};

struct OpResult {
    bool ok = false;
    std::vector<std::string> lines;
};

struct SymptomRollup {
    std::string name;
    i64 count = 0;
    i64 severity_sum = 0;
    i64 minutes = 0;
};

ParsedLine tokenize_line(const std::string &raw);
bool parse_int(const std::string &token, i64 &out);
bool bounded_int(const std::string &token, i64 low, i64 high, i64 &out);
bool valid_identifier(const std::string &token, std::size_t max_len);
bool expect_args(const ParsedLine &line, std::size_t count);

std::string band_for(i64 severity);
Condition clone_condition(const Condition &source);
bool build_condition(const std::string &id, const std::string &name, i64 severity,
                     i64 duration, Condition &out);
bool add_symptom(Condition &condition, const std::string &name, i64 severity, i64 minutes);
i64 symptom_severity_sum(const Condition &condition);
i64 symptom_minutes_sum(const Condition &condition);
i64 avg_symptom_x100(const Condition &condition);
i64 burden(const Condition &condition);

class Registry {
public:
    std::size_t count() const;
    Condition *find(const std::string &id);
    const Condition *find(const std::string &id) const;
    bool contains(const std::string &id) const;
    bool insert(const Condition &condition);
    bool replace(const Condition &condition);
    bool remove(const std::string &id);
    std::vector<const Condition *> all_records() const;
    Totals totals() const;

private:
    std::unordered_map<std::string, Condition> items_;
};

class Journal {
public:
    std::size_t count() const;
    bool has_capacity() const;
    bool record(const std::string &operation, const std::string &id, const Condition *before);
    Status rewind(Registry &registry, int steps);

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OpResult register_condition(const std::string &id, const std::string &name,
                                i64 severity, i64 duration);
    OpResult update_condition(const std::string &id, i64 severity, i64 duration);
    OpResult log_symptom(const std::string &id, const std::string &symptom,
                         i64 severity, i64 minutes);
    OpResult remove_condition(const std::string &id);
    OpResult rollback(int steps);
    Registry &registry();
    const Registry &registry() const;

private:
    Registry registry_;
    Journal journal_;
};

std::vector<const Condition *> apply_filter(const std::vector<const Condition *> &records,
                                            i64 min_severity, i64 min_duration);
std::vector<const Condition *> rank_burden(const std::vector<const Condition *> &records,
                                           std::size_t top_k);
std::vector<std::string> render_filter(const std::vector<const Condition *> &records,
                                       i64 min_severity, i64 min_duration);

std::vector<SymptomRollup> symptom_rollup(const Condition &condition);
std::vector<std::string> report_all(const Registry &registry);
std::vector<std::string> report_condition(const Condition &condition);

}  // namespace engine

#endif
