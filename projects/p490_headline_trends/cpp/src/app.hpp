#ifndef APP_HPP
#define APP_HPP
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <utility>

struct Item {
    std::string ident;
    std::string category;
    std::string title;
    long long sentiment;
    long long views;
    long long reactions;
    long long created_at;
};

struct Globals {
    std::vector<Item> items;
    long long clock;
};

struct Frame {
    int op;
    Item snapshot;
};

typedef std::pair<long long, std::string> ScorePair;
typedef std::vector<ScorePair> ScoreList;

struct History {
    std::vector<Frame> frames;
};

enum { OP_ADD = 0, OP_DEL = 1, OP_UPD = 2 };

// parser
std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool is_valid_id(const std::string &text);
bool is_valid_category(const std::string &text);
long long div_trunc(long long value, long long denom);
long long clamp_ll(long long value, long long low, long long high);

// store
void store_init(Globals &g);
Item *find_item(Globals &g, const std::string &ident);
void insert_item(Globals &g, const Item &item);
bool remove_item(Globals &g, const std::string &ident);
long long tick(Globals &g);

// history
void record_frame(History &h, int op, const Item &item);
bool undo_last(Globals &g, History &h, Frame &out);

// ranking
long long score_of(const Item &item, long long clock);
std::vector<Item> top_k(Globals &g, long long limit);

// query
std::vector<std::string> keywords_of(const std::string &title);
long long jaccard_bp(const std::vector<std::string> &left,
                     const std::vector<std::string> &right);
ScoreList list_articles(Globals &g, const std::string &category,
                        long long min_score);
ScoreList related(Globals &g, const std::string &ident, long long limit);

// analytics
std::string stats_line(Globals &g);

// mutations
std::vector<std::string> cmd_add(Globals &g, History &h,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmd_view(Globals &g, History &h,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_react(Globals &g, History &h,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmd_del(Globals &g, History &h,
                                 const std::vector<std::string> &tokens);
#endif
