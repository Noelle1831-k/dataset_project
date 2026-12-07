#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <exception>
#include <map>
#include <string>
#include <vector>

class AppError : public std::exception {
public:
    explicit AppError(const std::string &code);
    const char *what() const noexcept override;
    std::string code;
};

struct Match {
    std::string id;
    std::string sport;
    std::string player;
    int goals = 0;
    int assists = 0;
    int minutes = 0;
    int rating = 0;
};

struct AddFields {
    std::string id;
    std::string sport;
    std::string player;
    int goals = 0;
    int assists = 0;
    int minutes = 0;
    int rating = 0;
};

struct UpdateFields {
    std::string id;
    int goals = 0;
    int assists = 0;
    int minutes = 0;
    int rating = 0;
};

struct ListOptions {
    bool has_sport = false;
    std::string sport;
    bool has_minimum = false;
    int minimum = 0;
};

struct TopOptions {
    int limit = 0;
    bool has_sport = false;
    std::string sport;
};

struct StatsOptions {
    bool has_sport = false;
    std::string sport;
};

struct MutationResult {
    std::string action;
    std::string id;
};

struct HistoryEntry {
    std::string action;
    std::string id;
    bool has_before = false;
    Match before;
    bool has_after = false;
    Match after;
};

struct RankedMatch {
    Match record;
    int score = 0;
};

struct BestMatch {
    bool found = false;
    Match record;
    int score = 0;
    std::string best_id;
};

struct StatsSummary {
    int count = 0;
    int goals = 0;
    int assists = 0;
    int minutes = 0;
    int average = 0;
    std::string best_id;
    int best_score = 0;
};

class Store {
public:
    Store();
    void add(const Match &record);
    const Match *get(const std::string &id) const;
    void replace(const Match &record);
    void remove(const std::string &id);
    std::vector<Match> all() const;
    std::size_t size() const;
private:
    std::map<std::string, Match> records_;
};

class History {
public:
    History();
    void push(const HistoryEntry &entry);
    bool has_entries() const;
    bool pop(HistoryEntry &out);
    std::size_t size() const;
private:
    std::vector<HistoryEntry> entries_;
};

int parse_int(const std::string &text);
int require_int(const std::string &text, int low, int high);
std::string parse_token(const std::string &text, std::size_t limit);
std::string parse_sport(const std::string &text);
AddFields parse_add(const std::vector<std::string> &args);
UpdateFields parse_update(const std::vector<std::string> &args);
std::string parse_id(const std::vector<std::string> &args);
ListOptions parse_list(const std::vector<std::string> &args);
TopOptions parse_top(const std::vector<std::string> &args);
StatsOptions parse_stats(const std::vector<std::string> &args);

MutationResult apply_add(Store &store, History &history, const AddFields &fields);
MutationResult apply_update(Store &store, History &history, const UpdateFields &fields);
MutationResult apply_delete(Store &store, History &history, const std::string &id);
MutationResult apply_undo(Store &store, History &history);

std::vector<Match> filter_matches(const Store &store, bool has_sport,
                                  const std::string &sport, bool has_minimum,
                                  int minimum);
std::vector<Match> list_matches(const Store &store, bool has_sport,
                                const std::string &sport, bool has_minimum,
                                int minimum);
int count_matches(const Store &store, bool has_sport, const std::string &sport);

int performance_score(const Match &record);
std::vector<RankedMatch> rank_matches(const std::vector<Match> &matches, int limit);
BestMatch best_match(const std::vector<Match> &matches);

StatsSummary summarize(const std::vector<Match> &matches);
std::string format_stats(const StatsSummary &summary);

#endif
