#ifndef TRAFFIC_APP_HPP
#define TRAFFIC_APP_HPP

#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int MAX_ID = 1000000;
const int MAX_SEGMENTS = 256;
const int MAX_LANES = 8;
const int MAX_HOUR = 23;
const int MAX_OBS_PER_SEG = 24;
const int MAX_HISTORY = 256;

struct Obs {
    bool used;
    int vehicles;
    int speed;
    int occ;
};

struct Segment {
    int sid;
    std::string name;
    std::string cls;
    int lanes;
    int length_m;
    std::vector<Obs> obs;
};

struct Store {
    std::map<int, Segment> segs;
};

struct Snapshot {
    std::string name;
    std::string cls;
    int lanes;
    int length_m;
    std::vector<Obs> obs;
};

struct Action {
    std::string kind;
    int sid;
    Snapshot snap;
    int hour;
    bool had_prev;
    Obs prev;
};

struct History {
    std::vector<Action> stack;
};

std::vector<std::string> split_line(const std::string &line);
bool is_blank(const std::string &line);
bool parse_int(const std::string &token, int &out);
bool parse_bounded(const std::string &token, int low, int high, int &out, std::string &err);
bool valid_name(const std::string &token);
bool parse_class(const std::string &token);
bool known_command(const std::string &word);
int arity_of(const std::string &word);

Segment make_segment(int sid, const std::string &name, const std::string &cls, int lanes, int length_m);
Obs *slot_of(Segment &seg, int hour);
const Obs *slot_of(const Segment &seg, int hour);
bool put_obs(Segment &seg, int hour, int vehicles, int speed, int occ, Obs &prev);
void clear_obs(Segment &seg, int hour);
Snapshot take_snapshot(const Segment &seg);
void apply_snapshot(Segment &seg, const Snapshot &snap);
bool store_has(const Store &st, int sid);
Segment *store_get(Store &st, int sid);
bool store_add(Store &st, const Segment &seg);
bool store_remove(Store &st, int sid);
int store_count(const Store &st);
std::vector<int> store_ids(const Store &st);

void history_record_add(History &hist, int sid);
void history_record_del(History &hist, const Segment &seg);
void history_record_obs(History &hist, int sid, int hour, bool had_prev, const Obs &prev);
std::string history_undo(History &hist, Store &st);

std::string cmd_add(Store &st, History &hist, const std::vector<std::string> &tokens);
std::string cmd_obs(Store &st, History &hist, const std::vector<std::string> &tokens);
std::string cmd_del(Store &st, History &hist, const std::vector<std::string> &tokens);
std::string cmd_undo(Store &st, History &hist);

bool query_find(Store &st, const std::string &token, Segment *&seg, std::string &err);
bool query_match(const Segment &seg, const std::string &cls, int min_len, int max_len);
void sort_by_length(std::vector<Segment *> &rows);
std::vector<std::pair<int, const Obs *> > observed_hours(const Segment &seg);
std::string cmd_query(Store &st, const std::vector<std::string> &tokens);

int clamp_int(int value, int low, int high);
int exposure_of(int length_m);
int peak_shift(int hour);
int kernel_weight(int hour, int other);
int obs_risk(const Segment &seg, const Obs &slot);
int forecast(const Segment &seg, int hour);
std::pair<int, int> peak_risk(const Segment &seg);
std::string cmd_predict(Store &st, const std::vector<std::string> &tokens);
std::string cmd_rank(Store &st, const std::vector<std::string> &tokens);

std::string level_for(int value);
std::string cmd_stats(Store &st, const std::vector<std::string> &tokens);

std::string dispatch(Store &st, History &hist, const std::string &word, const std::vector<std::string> &tokens);

#endif
