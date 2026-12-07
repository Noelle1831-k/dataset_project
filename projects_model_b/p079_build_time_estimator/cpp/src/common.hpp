#ifndef BUILD_ESTIMATOR_COMMON_HPP
#define BUILD_ESTIMATOR_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadSyntax,
    UnknownCommand,
    InvalidId,
    BadField,
    DuplicateField,
    MissingField,
    BadValue,
    Exists,
    NotFound,
    BadArgument,
    NoHistory,
    Underflow,
    Full,
};

const char *status_text(Status status);

struct Fields {
    std::map<std::string, std::string> values;
};

struct Project {
    std::string ident;
    i64 modules = 0;
    i64 loc = 0;
    i64 complexity = 0;
    i64 team = 0;
};

struct Estimate {
    i64 compile = 0;
    i64 link = 0;
    i64 coordination = 0;
    i64 total = 0;
};

using Snapshot = std::map<std::string, Project>;

struct JournalEntry {
    std::string operation;
    std::string ident;
    Snapshot state;
};

class Registry {
public:
    bool add(const Project &project);
    bool put(const Project &project);
    const Project *get(const std::string &ident) const;
    bool remove(const std::string &ident);
    int count() const;
    int mutation_count() const;
    std::vector<Project> all_projects() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    i64 total_minutes() const;

private:
    Snapshot items_;
    int mutation_count_ = 0;
};

class JournalLog {
public:
    void record(const std::string &operation, const std::string &ident,
                const Snapshot &state);
    std::size_t depth() const;
    std::string describe_last() const;
    bool revert(int steps, Snapshot &target, Status &status);

private:
    std::deque<JournalEntry> entries_;
};

class Engine {
public:
    Engine(Registry &registry, JournalLog &journal);
    Status register_project(const std::vector<std::string> &tokens,
                            std::vector<std::string> &lines);
    Status update_project(const std::vector<std::string> &tokens,
                          std::vector<std::string> &lines);
    Status remove_project(const std::vector<std::string> &tokens,
                          std::vector<std::string> &lines);
    Status rollback(const std::vector<std::string> &tokens,
                    std::vector<std::string> &lines);
    Status filter(const std::vector<std::string> &tokens,
                  std::vector<std::string> &lines);
    Status leaderboard(const std::vector<std::string> &tokens,
                       std::vector<std::string> &lines);
    Status report(const std::vector<std::string> &tokens,
                  std::vector<std::string> &lines);

private:
    std::string describe(const Project &project) const;
    Registry &registry_;
    JournalLog &journal_;
};

Status lex_split(const std::string &line, std::vector<std::string> &tokens);
Status lex_decode_id(const std::string &raw, std::string &ident);
Status lex_decode_uint(const std::string &raw, i64 &value);
Status lex_decode_assignments(const std::vector<std::string> &tokens,
                              Fields &fields);
Status lex_validate_build(Fields &fields, bool require_all);
Status lex_validate_filter(Fields &fields);

Status dom_build(const std::string &ident, const Fields &fields, Project &out);
Status dom_apply(Project &project, const Fields &fields);
Status dom_check(const Project &project);
Estimate dom_estimate(const Project &project);
std::string dom_status_for(i64 total);

std::vector<std::string> srch_filter(const std::vector<Project> &projects,
                                     const Fields &filters);
std::vector<std::string> srch_leaderboard(const std::vector<Project> &projects,
                                          i64 limit);

struct ReportStats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 slow = 0;
};

ReportStats met_calculate(const std::vector<Project> &projects);
std::vector<std::string> met_report_lines(const std::vector<Project> &projects);

}  // namespace engine

#endif
