#ifndef TRAFFIC_APP_HPP
#define TRAFFIC_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Segment {
    std::string sid;
    std::string name;
    int lanes;
    int length;
    int speed;
    int volume;
    int occupancy;
    int incidents;
    int score;
    std::string status;
    int delay;

    Segment();
    Segment(const std::string &id, const std::string &label, int lane_count,
            int length_m, int speed_kmh);
    void refresh();
};

struct Store {
    std::map<std::string, Segment> segments;
    int count() const;
    bool has(const std::string &sid) const;
    Segment *get(const std::string &sid);
    bool add(const Segment &segment);
    bool remove(const std::string &sid);
    std::vector<Segment> all_segments() const;
    std::vector<Segment> snapshot() const;
    void restore(const std::vector<Segment> &snapshot);
};

struct History {
    struct Entry {
        std::string action;
        std::vector<Segment> state;
    };
    std::vector<Entry> entries;
    bool empty() const;
    int depth() const;
    void trim();
    void record(const std::string &action, const Store &store);
    bool undo(Store &store, std::string &action);
    void clear();
};

struct Stats {
    int n;
    int avg;
    int median;
    int max_score;
    int delay_total;
    int incident_total;
    std::map<std::string, int> counts;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_integer(const std::string &token, int &out);
bool parse_field(const std::string &token, int low, int high, int &out,
                 std::string &error);
bool valid_id(const std::string &token);
bool valid_name(const std::string &token);
bool valid_status(const std::string &token);

std::string score_status(int score);
int compute_score(int lanes, int volume, int occupancy, int incidents);
int compute_delay(int length_m, int speed_kmh, int score);

std::vector<std::string> mutate_add(Store &store, History &history,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> mutate_upd(Store &store, History &history,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> mutate_del(Store &store, History &history,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> mutate_obs(Store &store, History &history,
                                    const std::vector<std::string> &tokens);

std::vector<Segment> select_segments(const Store &store,
                                     const std::string &wanted);
std::map<std::string, int> count_by_status(const std::vector<Segment> &segments);
bool valid_filter(const std::string &value);

std::vector<Segment> rank_segments(std::vector<Segment> segments);
std::vector<Segment> top_segments(const Store &store, int limit,
                                  const std::string &wanted);
std::string rank_line(int position, const Segment &segment);
std::vector<std::string> build_rank_lines(const std::vector<Segment> &segments);

Stats compute_stats(const std::vector<Segment> &segments);
std::string format_stats(const Stats &stats);

std::vector<std::string> dispatch_command(const std::vector<std::string> &tokens,
                                          Store &store, History &history);

#endif
