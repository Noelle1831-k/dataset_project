#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

struct Stop {
    std::string sid;
    int pos;
    int r;
    int g;
    int b;
    int a;
    Stop();
    Stop(const std::string &sid_value, int pos_value, int red, int green,
         int blue, int alpha);
    Stop copy() const;
    int field(const std::string &name) const;
    void set_field(const std::string &name, int value);
};

struct Store {
    std::vector<Stop> items;
    Store();
    std::vector<Stop> snapshot() const;
    void restore(const std::vector<Stop> &snap);
    int find(const std::string &sid) const;
    bool add(const Stop &stop);
    bool remove(const std::string &sid);
    std::vector<Stop> ordered() const;
};

struct History {
    std::vector<std::vector<Stop> > frames;
    History();
    void push(const std::vector<Stop> &snapshot);
    int undo(Store &store);
    void clear();
    std::size_t depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &token);
long long parse_int(const std::string &token, long long low, long long high);
std::string require_id(const std::string &token);

std::string add_stop(Store &store, const std::vector<std::string> &tokens);
std::string set_stop(Store &store, const std::vector<std::string> &tokens);
std::string delete_stop(Store &store, const std::vector<std::string> &tokens);
std::string apply_mutation(Store &store, const std::vector<std::string> &tokens);
std::string undo_last(Store &store, History &history);

std::vector<int> blend_color(const Store &store, int pos);
std::vector<std::string> format_listing(const Store &store);

struct RankRow {
    long long score;
    int pos;
    std::string sid;
};

long long color_score(const Stop &stop);
std::vector<RankRow> ranked_stops(const Store &store);
bool top_stop(const Store &store, Stop &result);
std::vector<std::string> format_top(const Store &store, int count);

std::string format_stats(const Store &store);
std::vector<std::string> execute(Store &store, History &history,
                                const std::vector<std::string> &tokens);

#endif
