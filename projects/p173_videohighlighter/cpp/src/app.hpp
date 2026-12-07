#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_MS = 3600000;
const int MAX_SCORE = 1000;
const int MAX_CLIPS_LIMIT = 100;
const int MAX_ID_LEN = 16;
const int STORE_CAPACITY = 200;
const int HISTORY_LIMIT = 100;
const int DEFAULT_TARGET_MS = 60000;
const int DEFAULT_MAX_CLIPS = 10;
const int DEFAULT_MIN_SCORE = 0;

struct Clip {
    std::string id;
    int start;
    int end;
    int score;
};

struct Store {
    std::vector<Clip> clips;
    int target_ms;
    int max_clips;
    int min_score;
};

struct History {
    std::vector<Store> snaps;
    int dropped;
};

struct Parsed {
    std::string code;
    long long value;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_space(char ch);
bool is_digit_run(const std::string &tok);
bool parse_integer(const std::string &tok, long long &out_value);
bool valid_id(const std::string &tok);
Parsed classify_int(const std::string &tok, long long lo, long long hi);

Store new_store();
int clip_count(const Store &store);
bool has_clip(const Store &store, const std::string &cid);
const Clip *find_clip(const Store &store, const std::string &cid);
Clip *find_clip_mut(Store &store, const std::string &cid);
void put_clip(Store &store, const Clip &clip);
bool drop_clip(Store &store, const std::string &cid);
std::vector<std::string> clip_ids(const Store &store);
void set_config(Store &store, int target_ms, int max_clips, int min_score);
Store snapshot(const Store &store);
void restore(Store &store, const Store &snap);

History new_history();
int history_depth(const History &hist);
void push_history(Store &store, History &hist);
std::vector<std::string> cmd_undo(Store &store, History &hist, const std::vector<std::string> &tokens);

std::vector<std::string> cmd_config(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_add(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_update(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_del(Store &store, History &hist, const std::vector<std::string> &tokens);

bool id_less(const std::string &a, const std::string &b);
std::vector<std::string> sorted_ids(const Store &store);
std::string clip_line(const Clip &clip);
std::vector<std::string> cmd_list(const Store &store, const std::vector<std::string> &tokens);

int clip_duration(const Clip &clip);
bool rank_less(const Clip &a, const Clip &b);
bool overlaps(const Clip &a, const Clip &b);
std::vector<Clip> eligible(const Store &store);
std::vector<std::string> cmd_build(const Store &store, const std::vector<std::string> &tokens);

int interval_pairs(const std::vector<Clip> &clips);
int median_score(std::vector<int> scores);
std::vector<std::string> cmd_stats(const Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> run_lines(const std::vector<std::string> &lines);

#endif
