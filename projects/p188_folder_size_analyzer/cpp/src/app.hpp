#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_FOLDERS = 512;
const int MAX_HISTORY = 64;
const int MAX_DEPTH = 1024;
const long long INT_LIMIT = 2000000000LL;

struct Folder {
    int id;
    int parent;
    std::string name;
    long long size;
    long long files;
};

struct HistoryEntry {
    std::string kind;
    int id;
    long long size;
    long long files;
    std::vector<int> ids;
    std::vector<Folder> records;
    HistoryEntry() : kind(""), id(0), size(0), files(0) {}
};

struct State {
    std::vector<Folder> folders;
    std::vector<HistoryEntry> history;
};

struct Totals {
    std::vector<long long> size;
    std::vector<long long> files;
};

struct RankRow {
    int id;
    std::string path;
    long long total;
    long long files;
};

struct RangeRow {
    Folder folder;
    std::string path;
};

struct StatReport {
    int id;
    std::string path;
    long long own;
    long long files;
    long long total;
    long long total_files;
    int depth;
    int children;
    int descendants;
};

struct Aggregate {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long largest;
    long long smallest;
    long long outliers;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool parse_nonneg(const std::string &text, long long &value);
bool parse_id(const std::string &text, int &value);
bool parse_parent(const std::string &text, int &value);
bool valid_name(const std::string &text);
std::string command_of(const std::vector<std::string> &tokens);

State new_state();
Folder *find_folder(State &state, int fid);
int folder_index(State &state, int fid);
std::string folder_path(State &state, const Folder &folder);
int folder_depth(State &state, const Folder &folder);
Folder *path_exists(State &state, const std::string &path);
int child_count(State &state, int fid);
std::vector<Folder> descendant_rows(State &state, int fid);
void insert_folder(State &state, const Folder &folder);
void remove_folder(State &state, int fid);

std::vector<std::string> do_add(State &state, const std::vector<std::string> &args);
std::vector<std::string> do_update(State &state, const std::vector<std::string> &args);
std::vector<std::string> do_delete(State &state, const std::vector<std::string> &args);

void record(State &state, const HistoryEntry &entry);
bool pop_entry(State &state, HistoryEntry &out);
std::vector<std::string> undo(State &state);

std::vector<RangeRow> range_scan(State &state, long long low, long long high);
bool stat_report(State &state, int fid, StatReport &out);

Totals subtree_totals(State &state);
std::vector<RankRow> ranked(State &state);
std::vector<RankRow> top_k(State &state, long long count);

Aggregate summarize(State &state);
std::vector<std::string> format_agg(State &state);

std::vector<std::string> render_stat(State &state, const std::vector<std::string> &args);
std::vector<std::string> render_top(State &state, const std::vector<std::string> &args);
std::vector<std::string> render_range(State &state, const std::vector<std::string> &args);
std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);

#endif
