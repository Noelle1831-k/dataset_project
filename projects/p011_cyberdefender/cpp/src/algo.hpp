#ifndef CD_ALGO_HPP
#define CD_ALGO_HPP

#include <map>
#include <string>
#include <vector>

struct Event;

std::map<std::string, int> src_counts(const std::vector<Event> &evs);

double base_weight(int sev);

double risk_score(const Event &ev, const std::map<std::string, int> &counts);

std::string level_of(double score);

struct RankRow {
    double score;
    std::string eid;
};

std::vector<RankRow> ranked(const std::vector<Event> &evs, int min_sev);

struct Stats {
    int n;
    double avg;
    double max_score;
    double min_score;
    int srcs;
};

Stats aggregate(const std::vector<Event> &evs);

int apply_batch(std::vector<Event> &evs, const std::string &mode, const std::string &src, int k);

bool before_rank(const RankRow &a, const RankRow &b);

#endif
