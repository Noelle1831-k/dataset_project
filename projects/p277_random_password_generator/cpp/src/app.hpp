#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_PROFILES = 64;
const int MAX_HISTORY = 64;
const int MAX_PASSWORD = 129;
const int DEFAULT_SEED = 20260401;

struct Profile {
    std::string name;
    int length;
    int classes;
    int noambig;
};

struct Store {
    std::vector<Profile> profiles;
    int seed;
    uint32_t prng;
};

struct Snapshot {
    std::string action;
    std::string name;
    bool has_before;
    Profile before;
};

struct History {
    std::vector<Snapshot> items;
};

struct PasswordInfo {
    int length;
    int score;
    int classes;
    int unique;
    int ambiguous;
};

struct Stats {
    long long total;
    long long total_length;
    std::vector<int> length_counts;
    int min_score;
    int max_score;
};

/* parser.cpp */
std::vector<std::string> tokenize_line(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool valid_name(const std::string &name);
bool parse_classes(const std::string &text, int &mask);
std::string classes_text(int mask);
bool parse_flag(const std::string &text, int &flag);
bool valid_password(const std::string &text);

/* store.cpp */
void store_init(Store &store);
Profile *store_find(Store &store, const std::string &name);
bool store_remove(Store &store, const std::string &name);
void store_upsert(Store &store, const Profile &profile);
void store_reset_seed(Store &store, int seed);
uint32_t store_next_rand(Store &store);
int store_rand_below(Store &store, int bound);
int class_pool_text(int mask, int bit, int noambig, std::string &pool);
int combined_pool_text(int mask, int noambig, std::string &pool);
int pool_size(int mask, int noambig);

/* mutations.cpp */
std::string add_profile(Store &store, History &history, const std::string &name,
                        int length, int classes, int noambig);
std::string update_profile(Store &store, History &history, const std::string &name,
                           int length, int classes, int noambig);
std::string delete_profile(Store &store, History &history, const std::string &name);
std::string generate_passwords(Store &store, const std::string &name, int count,
                               Stats &stats, std::vector<std::string> &passwords);

/* history.cpp */
void history_init(History &history);
void history_record(History &history, const std::string &action,
                    const std::string &name, const Profile *before);
bool history_undo(History &history, Store &store, Snapshot &result);

/* query.cpp */
bool query_matches(const Profile &profile, const std::string &mode);
std::vector<Profile> query_filtered(Store &store, const std::string &mode);
std::string format_item(const Profile &profile);

/* ranking.cpp */
int floor_log2(int value);
int ranking_capacity(const Profile &profile);
std::vector<Profile> ranking_top(Store &store, int limit);

/* analytics.cpp */
void stats_init(Stats &stats);
void stats_record(Stats &stats, const PasswordInfo &info);
long long stats_median_length(Stats &stats);
PasswordInfo analyze_password(const std::string &password);

#endif
