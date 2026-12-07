#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <utility>

constexpr int NAME_LIMIT = 16;
constexpr int IDX_LIMIT = 1000;
constexpr int VAL_LIMIT = 500;
constexpr int SAMPLE_CAP = 50;
constexpr int HISTORY_CAP = 32;

struct Sample {
    int index;
    int value;
};

struct Variable {
    std::string name;
    std::string group;
    std::vector<Sample> samples;
    int count() const;
    int find_sample(int index) const;
    bool put_sample(int index, int value);
    bool drop_sample(int index);
    void sort_samples();
    long long sum_values() const;
    long long sum_squares() const;
    int mean_milli() const;
    long long var_num() const;
};

struct Store {
    std::vector<Variable> variables;
    Variable *lookup(const std::string &name);
    const Variable *lookup(const std::string &name) const;
    bool create(const std::string &name, const std::string &group);
    std::vector<Variable> ordered() const;
    int total_samples() const;
    Store snapshot() const;
    void restore(const Store &snapshot);
};

struct HistoryEntry {
    std::string command;
    Store state;
};

struct History {
    std::vector<HistoryEntry> entries;
    void record(const std::string &command, const Store &store);
    bool undo(Store &store, std::string &command);
    int depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
std::string normalize_command(const std::string &token);
bool is_name(const std::string &text);
bool scan_integer(const std::string &text, long long limit, long long &out);
bool parse_index(const std::string &text, int &out);
bool parse_value(const std::string &text, int &out);
bool parse_positive(const std::string &text, int maximum, int &out);

std::vector<std::string> command_var(Store &store, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> command_add(Store &store, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> command_del(Store &store, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> command_undo(Store &store, History &history,
                                      const std::vector<std::string> &args);

std::vector<std::string> query_list(Store &store,
                                    const std::vector<std::string> &args);
std::vector<std::string> query_range(Store &store,
                                     const std::vector<std::string> &args);

std::vector<std::string> command_rank(Store &store,
                                      const std::vector<std::string> &args);

long long isqrt(long long number);
std::string direction(long long rbp);
std::string strength(long long rbp);
std::pair<long long, int> correlation(const Variable &first, const Variable &second);
std::vector<std::string> command_corr(Store &store,
                                     const std::vector<std::string> &args);
std::vector<std::string> command_stats(Store &store);
std::vector<std::string> command_matrix(Store &store);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens);
int run_stream();

#endif
