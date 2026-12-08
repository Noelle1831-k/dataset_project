#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

inline const std::string PENDING = "PENDING";
inline const std::string ACTIVE = "ACTIVE";
inline const std::string BLOCKED = "BLOCKED";
inline const std::string REVIEW = "REVIEW";
inline const std::string READY = "READY";
inline const std::string FINALIZED = "FINALIZED";
inline const std::vector<std::string> STATUSES = {
    PENDING, ACTIVE, BLOCKED, REVIEW, READY, FINALIZED
};
inline constexpr i64 QUALITY_FLOOR = 2500;
inline constexpr i64 READY_QUALITY = 8000;
inline constexpr i64 MAX_INT = 2147483647;

struct Job {
    std::string id;
    std::string lang;
    i64 total = 0;
    i64 chars = 0;
    i64 translated = 0;
    i64 quality = 0;
    i64 attempts = 0;
    std::string status = PENDING;
    i64 final_score = -1;
};

struct Snapshot {
    bool exists = false;
    Job job;
};

struct Parsed {
    std::string command;
    std::unordered_map<std::string, std::string> args;
    std::string error;
};

struct Result {
    bool ok = true;
    std::vector<std::string> lines;
};

Parsed parse_line(const std::string &text);
bool parse_uint(const std::string &text, i64 maximum, i64 &value);
bool parse_id(const std::string &text, std::string &value);
bool parse_lang(const std::string &text, std::string &value);
bool require_keys(const Parsed &parsed, std::initializer_list<const char *> keys);
bool reject_extra(const Parsed &parsed, std::initializer_list<const char *> keys);
std::string trim(const std::string &text);

Job make_job(const std::string &id, const std::string &lang, i64 total, i64 chars);
Snapshot make_snapshot(const Job &job);
Job job_from_snapshot(const Snapshot &snapshot);
std::string derive_status(i64 translated, i64 quality, i64 total);
i64 coverage_bps(const Job &job);
i64 projected_score(const Job &job);
i64 score_of(const Job &job);
std::string progress_text(const Job &job);
bool valid_status(const std::string &status);

class Registry {
public:
    bool add(const Job &job);
    void put(const Job &job);
    bool remove(const std::string &job_id);
    bool has(const std::string &job_id) const;
    Job *get(const std::string &job_id);
    const Job *get(const std::string &job_id) const;
    std::vector<Job> values() const;
    std::size_t count() const;
    std::map<std::string, i64> status_counts() const;
    Snapshot snapshot(const std::string &job_id) const;
    void restore(const std::string &job_id, const Snapshot &snapshot);
    std::pair<i64, i64> totals() const;

private:
    std::unordered_map<std::string, Job> jobs_;
};

class JournalLog {
public:
    void record(const std::string &job_id, const Snapshot &before, const std::string &action);
    i64 count_for(const std::string &job_id) const;
    bool take(const std::string &job_id, i64 steps, Snapshot &before);
    std::vector<std::string> actions_for(const std::string &job_id) const;

private:
    struct Entry {
        std::string job_id;
        Snapshot before;
        std::string action;
    };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Result register_job(const Parsed &parsed);
    Result update(const Parsed &parsed);
    Result finalize(const Parsed &parsed);
    Result remove_job(const Parsed &parsed);
    Result rollback(const Parsed &parsed);

private:
    Registry &registry_;
    JournalLog &journal_;
};

class SearchEngine {
public:
    explicit SearchEngine(Registry &registry);
    Result filter_jobs(const Parsed &parsed);

private:
    Registry &registry_;
};

std::string format_job(const Job &job);
i64 mean_int(const std::vector<i64> &values);
i64 median_int(const std::vector<i64> &values);
i64 percentile_int(const std::vector<i64> &values, int percent);
std::vector<std::string> evaluate_metrics(Registry &registry);

} // namespace engine
