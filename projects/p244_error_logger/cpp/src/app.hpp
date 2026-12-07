#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Record {
    int id;
    std::string project;
    std::string module;
    std::string sev;
    long long ts;
    std::string msg;
    std::string status;
    std::vector<std::string> tags;
};

struct Store {
    std::map<int, Record> items;
};

struct Inverse {
    std::string op;
    int id;
    std::string sev;
    long long ts;
    std::string msg;
    std::string tag;
    std::string status;
    Record rec;
    bool has_rec;
};

struct Entry {
    int seq;
    std::string action;
    int id;
};

struct History {
    std::vector<Inverse> stack;
    std::vector<Entry> entries;
    int seq;
};

struct MutationOutcome {
    std::string err;
    std::string action;
    int id;
    bool has_inverse;
    Inverse inv;
    std::string reply;
};

std::vector<std::string> split_tokens(const std::string &line);
bool is_digits(const std::string &text);
bool parse_int_token(const std::string &token, long long &out);
bool parse_pos_id(const std::string &token, int &out);
bool valid_slug(const std::string &token, std::size_t maxlen);
int severity_weight(const std::string &token);
std::string severity_name(int weight);
bool parse_message(const std::vector<std::string> &tokens, std::size_t start, std::string &out);
bool valid_status(const std::string &token);
bool valid_tag(const std::string &token);

Record make_record(int id, const std::string &project, const std::string &module,
                   const std::string &sev, long long ts, const std::string &msg);
bool store_has(const Store &store, int id);
Record *store_get(Store &store, int id);
bool store_is_full(const Store &store);
void store_put(Store &store, const Record &rec);
bool store_drop(Store &store, int id, Record &out);
std::vector<int> store_ids(const Store &store);
std::vector<int> store_filter_ids(const Store &store, const std::string &project,
                                  const std::string &sev, const std::string &status,
                                  const std::string &tag);
std::vector<std::string> store_projects(const Store &store);

MutationOutcome mut_add(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_update(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_tag(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_untag(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_resolve(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_reopen(Store &store, const std::vector<std::string> &tokens);
MutationOutcome mut_del(Store &store, const std::vector<std::string> &tokens);

void history_push(History &hist, const std::string &action, int id, const Inverse *inv);
int history_depth(const History &hist);
bool history_record(Store &store, int rid, const std::string &tag, const std::string &direction);
bool apply_inverse(Store &store, const Inverse &inv);
std::vector<std::string> cmd_undo(Store &store, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_history(const History &hist,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> cmd_depth(const History &hist);

std::vector<std::string> cmd_get(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_query(Store &store, const std::vector<std::string> &tokens);
bool match_record(const Record &rec, const std::string &project, const std::string &sev,
                  const std::string &status);
std::vector<int> scan_open(Store &store, const std::string &project);

int record_score(const Record &rec);
bool better_record(const Record &left, const Record &right);
std::vector<Record> sort_records(std::vector<Record> pool);
const Record *best_record(const std::vector<Record> &pool);
std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &tokens);

std::vector<Record> gather(Store &store, const std::string &project);
long long median_weight(std::vector<long long> weights);
std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(Store &store, History &hist,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> run_stream(const std::string &text);

#endif
