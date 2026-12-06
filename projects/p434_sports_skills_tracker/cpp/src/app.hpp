#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ID_LEN = 31;
const int MAX_NAME_LEN = 63;
const int MAX_CATEGORY_LEN = 31;
const long long INT_LIMIT = 1000000000000LL;
const int MAX_SKILLS = 1024;
const int MAX_HISTORY = 1024;
const int TOP_LIMIT = 100;

struct Skill {
    std::string sid;
    std::string name;
    std::string category;
    int difficulty;
    int target;
    long long total_reps;
    long long total_points;
    long long best;
    int log_count;
    int status;
    Skill();
    Skill(const std::string &id, const std::string &label, const std::string &cat, int diff, int tgt);
    Skill clone() const;
    std::string status_name() const;
};

struct Snapshot {
    bool existed;
    Skill prev;
    Snapshot(bool had, const Skill &before);
};

struct Store {
    std::vector<Skill> skills;
    std::vector<Snapshot> history;
    int count() const;
    int find_index(const std::string &sid) const;
    Skill *get(const std::string &sid);
    const Skill *get(const std::string &sid) const;
    bool add(const Skill &skill);
    bool remove_at(int idx);
    std::vector<Skill> sorted_by_id() const;
};

int progress_of(const Skill &skill);
int status_index(const std::string &token);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, long long &out);
bool is_ident(const std::string &token, int max_len);

int history_depth(const Store &store);
void history_record(Store &store, bool existed, const Skill &prev);
std::string history_undo(Store &store);

std::string do_add(Store &store, const std::vector<std::string> &tokens);
std::string do_log(Store &store, const std::vector<std::string> &tokens);
std::string do_set(Store &store, const std::vector<std::string> &tokens);
std::string do_del(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> list_lines(Store &store, const std::string *category);
std::vector<std::string> search_lines(Store &store, const std::string &term);

std::vector<const Skill *> ranked(const Store &store, const std::string *category);
std::vector<std::string> top_lines(Store &store, int k, const std::string *category);
std::string best_id(const Store &store);

long long median_points(const std::vector<Skill> &skills);
std::string stats_line(const Store &store);

int dispatch(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out);

#endif
