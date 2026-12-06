#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_ID_LEN = 32;
const int MAX_NAME_LEN = 96;
const long long MAX_ABS_INT = 1000000;
const long long MAX_SALES = 100000000;
const std::size_t HISTORY_LIMIT = 8192;

struct Rep {
    std::string rid;
    std::string name;
    bool active;
};

struct Terr {
    std::string tid;
    std::string name;
    long long quota;
    std::string region;
    long long sales;
    std::string rep;
};

struct Store {
    std::vector<Rep> reps;
    std::vector<Terr> terrs;
};

struct Snapshot {
    std::vector<Rep> reps;
    std::vector<Terr> terrs;
};

struct History {
    std::vector<Snapshot> stack;
};

namespace prs {
std::vector<std::string> tokenize(const std::string &line);
void head_and_rest(const std::string &line, std::string &cmd, std::string &rest);
void split_fields(const std::string &rest, int count, std::vector<std::string> &fields, std::string &tail);
bool parse_int(const std::string &tok, long long &out);
bool parse_non_negative(const std::string &tok, long long &out);
bool valid_id(const std::string &tok);
bool valid_region(const std::string &tok);
bool valid_name(const std::string &text);
}

namespace store {
Rep *find_rep(Store &st, const std::string &rid);
Terr *find_terr(Store &st, const std::string &tid);
std::vector<Terr *> assigned_terrs(Store &st, const std::string &rid);
void add_rep(Store &st, const std::string &rid, const std::string &name);
void add_terr(Store &st, const std::string &tid, const std::string &name, long long quota, const std::string &region);
bool drop_rep(Store &st, const std::string &rid);
Snapshot snapshot(const Store &st);
void restore(Store &st, const Snapshot &snap);
}

namespace hist {
void push(History &h, const Snapshot &snap);
std::size_t depth(const History &h);
bool undo(History &h, Store &st, long long count, long long &replayed);
void reset(History &h);
}

namespace mut {
std::vector<std::string> add_rep(Store &st, History &h, const std::string &rest);
std::vector<std::string> add_terr(Store &st, History &h, const std::string &rest);
std::vector<std::string> assign(Store &st, History &h, const std::string &rest);
std::vector<std::string> record(Store &st, History &h, const std::string &rest);
std::vector<std::string> unassign(Store &st, History &h, const std::string &rest);
std::vector<std::string> set_active(Store &st, History &h, const std::string &rest);
std::vector<std::string> del_rep(Store &st, History &h, const std::string &rest);
}

namespace qry {
std::string terr_line(const Terr &item);
std::vector<std::string> query_cmd(Store &st, const std::string &rest);
}

namespace rank {
long long attainment(const Terr &item);
std::vector<std::string> rank_cmd(Store &st, const std::string &rest);
}

namespace ana {
long long median_of(const std::vector<long long> &values);
std::vector<std::string> stats_cmd(Store &st, const std::string &rest);
}

#endif
