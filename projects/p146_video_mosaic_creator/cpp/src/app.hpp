#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

constexpr int MAX_PROJECTS = 64;
constexpr int MAX_CLIPS = 1024;
constexpr int MAX_HISTORY = 4096;

struct CommandError {
    std::string code;

    explicit CommandError(const std::string &value) : code(value) {}
};

struct Project {
    std::string id;
    int rows = 0;
    int cols = 0;
};

struct Clip {
    std::string id;
    std::string project_id;
    int cell = 0;
    long long duration_ms = 0;
    long long speed_bp = 0;
};

struct HistoryEntry {
    std::string kind;
    std::string project_id;
    std::string clip_id;
    bool has_prior = false;
    Clip prior;
};

struct Store {
    std::map<std::string, Project> projects;
    std::map<std::string, Clip> clips;
    std::vector<HistoryEntry> history;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &text);
int parse_integer(const std::string &text, int low, int high);
void expect_argc(const std::vector<std::string> &tokens, int count);
std::string expect_id(const std::string &text);

Project *find_project(Store &store, const std::string &pid);
const Project *find_project(const Store &store, const std::string &pid);
Clip *find_clip(Store &store, const std::string &cid);
const Clip *find_clip(const Store &store, const std::string &cid);
std::vector<Clip> project_clips(const Store &store, const std::string &pid);
Clip *cell_owner(Store &store, const std::string &pid, int cell);
int cell_count(const Project &project);
bool has_project_capacity(const Store &store);
bool has_clip_capacity(const Store &store);

void history_record(Store &store, const std::string &kind,
                    const std::string &pid, const std::string &cid,
                    const Clip *prior);
std::string history_undo(Store &store);

std::string create_project(Store &store, const std::string &pid, int rows, int cols);
std::string add_clip(Store &store, const std::string &pid, const std::string &cid,
                     int cell, long long duration_ms, long long speed_bp);
std::string move_clip(Store &store, const std::string &cid, int cell);
std::string update_clip(Store &store, const std::string &cid,
                        long long duration_ms, long long speed_bp);
std::string remove_clip(Store &store, const std::string &cid);

std::string query_report(const Store &store, const std::string &pid,
                         const std::string &field, int low, int high);
long long effective_ms(const Clip &clip);
bool comes_before(const Clip &left, const Clip &right);
std::vector<Clip> insertion_order(const std::vector<Clip> &clips);
std::string rank_report(const Store &store, const std::string &pid, int limit);
long long median_value(std::vector<long long> values);
std::string stats_report(const Store &store, const std::string &pid);

std::string dispatch(Store &store, const std::string &line);
int run_cli();

#endif
