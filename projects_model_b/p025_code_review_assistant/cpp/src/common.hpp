#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct EngineError : std::runtime_error {
    explicit EngineError(const std::string &code) : std::runtime_error(code) {}
};

struct Args {
    std::string command;
    std::unordered_map<std::string, std::string> values;
};

struct FileRec {
    std::string id;
    std::string lang;
    i64 loc = 0;
};

struct IssueRec {
    std::string id;
    std::string file_id;
    std::string rule;
    std::string severity;
    i64 line = 0;
};

struct Registry {
    std::unordered_map<std::string, FileRec> files;
    std::unordered_map<std::string, IssueRec> issues;
};

struct JournalLog {
    i64 revision = 0;
    std::vector<Registry> snapshots;
    JournalLog();
    void commit(const Registry &registry);
    Registry restore(i64 target) const;
    bool available(i64 target) const;
    std::size_t depth() const;
};

struct RankRow { i64 risk = 0; i64 open = 0; std::string file_id; };
struct Summary { i64 files = 0, issues = 0, risk = 0, median = 0, p90 = 0, critical = 0, rev = 0; };

bool lex_id(const std::string &value);
bool lex_rule(const std::string &value);
Args lex_parse(const std::string &line);
i64 lex_int(const std::string &text, i64 low, i64 high);
bool lex_has(const Args &args, const std::string &key);
std::string lex_required(const Args &args, const std::string &key);
std::string lex_optional(const Args &args, const std::string &key, const std::string &fallback);
void lex_only(const Args &args, std::initializer_list<const char *> allowed);

i64 dom_weight(const std::string &severity);
FileRec dom_file(const std::string &id, const std::string &lang, const std::string &loc);
IssueRec dom_issue(const std::string &id, const std::string &file_id, const std::string &rule,
                   const std::string &severity, const std::string &line, i64 file_loc);
std::string dom_severity(const std::string &value);
i64 dom_line(const std::string &value, i64 file_loc);

void reg_add_file(Registry &registry, const FileRec &record);
void reg_add_issue(Registry &registry, const IssueRec &record);
const FileRec &reg_file(const Registry &registry, const std::string &id);
const IssueRec &reg_issue(const Registry &registry, const std::string &id);
IssueRec &reg_issue(Registry &registry, const std::string &id);
void reg_drop_issue(Registry &registry, const std::string &id);
Registry reg_clone(const Registry &registry);

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;
    std::vector<std::string> register_file(const Args &args);
    std::vector<std::string> raise_issue(const Args &args);
    std::vector<std::string> amend(const Args &args);
    std::vector<std::string> remove(const Args &args);
    std::vector<std::string> rollback(const Args &args);
};

std::vector<IssueRec> srch_filter(const Registry &registry, const Args &args);
std::vector<RankRow> srch_rank(const Registry &registry, i64 top);
i64 met_median(std::vector<i64> values);
i64 met_percentile90(std::vector<i64> values);
Summary met_summary(const Registry &registry, i64 revision);
std::string met_render(const Summary &summary);
std::string met_inspect(const IssueRec &record);
} // namespace engine
