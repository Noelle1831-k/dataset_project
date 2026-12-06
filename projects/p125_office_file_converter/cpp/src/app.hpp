#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace app {

constexpr long long DEFAULT_PRIORITY = 40;
constexpr long long MAX_BYTES = 1000000000;
constexpr long long MAX_PAGES = 10000;

struct AppError {
    std::string code;
    explicit AppError(const std::string &text) : code(text) {}
};

struct Job {
    std::string id;
    std::string src;
    std::string dst;
    std::string status;
    long long bytes;
    long long pages;
    long long priority;
    long long cost;
    long long quality;
    Job();
};

struct Store {
    std::map<std::string, Job> jobs;
    std::size_t size() const;
    bool has(const std::string &jid) const;
    Job *find(const std::string &jid);
    const Job *find(const std::string &jid) const;
    Job &must_get(const std::string &jid);
    void put(const Job &job);
    bool drop(const std::string &jid);
    std::vector<std::string> ids() const;
    bool snapshot(const std::string &jid, Job &out) const;
    void restore(const std::string &jid, bool present, const Job &snap);
    std::vector<Job> pending() const;
    std::vector<Job> done() const;
    long long total_bytes() const;
};

struct Record {
    std::string cmd;
    std::string id;
    bool has_snap;
    Job snap;
    Record();
};

struct History {
    std::vector<Record> stack;
};

std::string to_upper(const std::string &text);
std::vector<std::string> tokenize_line(const std::string &line);
void expect_args(const std::vector<std::string> &args, std::size_t count);
bool is_int_token(const std::string &tok);
long long parse_int_token(const std::string &tok, long long low, long long high);
std::string validate_id(const std::string &tok);
std::string parse_format(const std::string &tok);
void resolve_conversion(const std::string &src_tok, const std::string &dst_tok,
                        std::string &out_src, std::string &out_dst);
long long cost_of(const std::string &src, const std::string &dst,
                  long long nbytes, long long pages);
long long quality_of(const std::string &dst, long long nbytes);

std::string cmd_add(Store &store, History &hist, const std::vector<std::string> &args);
std::string cmd_set(Store &store, History &hist, const std::vector<std::string> &args);
std::string cmd_run(Store &store, History &hist, const std::vector<std::string> &args);
std::string cmd_del(Store &store, History &hist, const std::vector<std::string> &args);

Record build_record(const std::string &cmd, const std::string &jid, bool present,
                    const Job &snap);
void push_record(History &hist, const Record &record);
Record pop_record(History &hist);
std::string undo(Store &store, History &hist);

std::vector<Job> select_jobs(const Store &store, const std::string &scope);
std::string format_row(const Job &job);
std::vector<std::string> cmd_list(const Store &store,
                                  const std::vector<std::string> &args);
long long count_where(const Store &store, const std::string &field,
                      const std::string &value);

bool rank_less(const Job &a, const Job &b);
std::vector<Job> top_pending(const Store &store, long long limit);
std::vector<std::string> cmd_rank(const Store &store,
                                  const std::vector<std::string> &args);

long long mean_of(long long total, long long count);
long long median_of(std::vector<long long> values);
std::vector<std::string> cmd_stats(const Store &store,
                                   const std::vector<std::string> &args);

}  // namespace app

#endif
