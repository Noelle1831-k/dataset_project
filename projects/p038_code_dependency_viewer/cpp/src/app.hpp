#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

struct Module {
    std::string id;
    std::string name;
    std::string kind;
    long long lines;
};

struct Store {
    std::map<std::string, Module> mods;
    std::vector<std::string> order;
    std::vector<std::pair<std::string, std::string> > edges;
};

struct RankRow {
    std::string id;
    long long lines;
    long long impact;
};

struct History {
    std::vector<Store> stack;
};

std::vector<std::string> tokenize(const std::string &line);
bool ident_ok(const std::string &tok);
bool parse_int(const std::string &tok, long long lo, long long hi, long long &out);
bool is_kind(const std::string &tok);
bool is_filter(const std::string &tok);

bool has_module(const Store &st, const std::string &id);
const Module *get_module(const Store &st, const std::string &id);
std::size_t module_count(const Store &st);
void add_module(Store &st, const std::string &id, const std::string &name,
                const std::string &kind, long long lines);
void del_module(Store &st, const std::string &id);
int edge_index(const Store &st, const std::string &a, const std::string &b);
void add_edge(Store &st, const std::string &a, const std::string &b);
int drop_incident(Store &st, const std::string &mid);
std::vector<std::string> sorted_ids(const Store &st);
Store clone_store(const Store &st);

bool is_mutator(const std::string &verb);
std::string do_add(Store &st, const std::vector<std::string> &toks);
std::string do_dep(Store &st, const std::vector<std::string> &toks);
std::string do_del(Store &st, const std::vector<std::string> &toks);
std::string apply_mutation(Store &st, const std::vector<std::string> &toks);

void history_push(History &h, const Store &st);
bool history_undo(History &h, Store &st);

std::vector<std::string> out_neighbors(const Store &st, const std::string &mid);
std::vector<std::string> in_neighbors(const Store &st, const std::string &mid);
bool bfs_path(const Store &st, const std::string &a, const std::string &b,
              std::vector<std::string> &path);
std::vector<std::string> impact_set(const Store &st, const std::string &mid);
std::pair<int, int> degrees(const Store &st, const std::string &mid);
std::vector<Module> list_mods(const Store &st, const std::string &kind);

std::vector<RankRow> rank_rows(const Store &st);
std::vector<RankRow> top_rows(const Store &st, long long k);
std::vector<std::string> format_top(const std::vector<RankRow> &rows);

std::string stats_line(const Store &st);
std::string impact_line(const Store &st, const std::string &mid);
std::vector<std::string> list_lines(const Store &st, const std::string &kind);

#endif
