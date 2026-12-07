#ifndef APP_HPP
#define APP_HPP

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_TOKENS = 16;

struct Filter {
    int id;
    std::string name;
    std::string category;
    std::vector<std::string> tags;
    int strength;
    int favorite;
};

struct Store {
    std::vector<Filter> items;
};

struct History {
    std::vector<std::vector<Filter>> snaps;
};

Store new_store();
int find_index(const Store &store, int fid);
Filter *find_filter(Store &store, int fid);
bool add_filter(Store &store, const Filter &record);
bool remove_filter(Store &store, int fid);
std::vector<Filter> clone_filters(const Store &store);
int store_count(const Store &store);

History new_history();
void history_push(History &history, const Store &store);
int history_count(const History &history);
int history_undo(History &history, Store &store);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int_strict(const std::string &text, int &out);
bool valid_token(const std::string &text, std::size_t limit);
bool valid_tag(const std::string &text);
bool parse_tags(const std::string &text, std::vector<std::string> &tags,
                std::string &error);
std::string join_tags(const std::vector<std::string> &tags);
bool within_range(int value, int low, int high);

std::string add_command(Store &store, History &history,
                        const std::vector<std::string> &args);
std::string update_command(Store &store, History &history,
                           const std::vector<std::string> &args);
std::string delete_command(Store &store, History &history,
                           const std::vector<std::string> &args);
std::string batch_command(Store &store, History &history,
                          const std::vector<std::string> &args);

std::string format_filter(const Filter &item);
std::vector<std::string> list_filters(Store &store, const std::string &category,
                                      const std::string &tag, int low, int high);
std::string get_filter(Store &store, int fid, bool &found);

int strength_component(const Filter &item);
int tag_component(const Filter &item);
int preference_component(const Filter &item);
int filter_score(const Filter &item);
std::vector<std::string> rank_filters(Store &store, int limit,
                                      const std::string &category);

std::vector<std::string> build_stats(Store &store, const std::string &category);

#endif
