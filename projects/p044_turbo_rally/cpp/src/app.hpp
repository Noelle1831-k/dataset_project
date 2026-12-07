#ifndef TURBO_RALLY_APP_HPP
#define TURBO_RALLY_APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

const int CAPACITY = 48;
const int SEGMENT_METRES = 100;
const int VID_MAX = 16;
const int VEH_NAME_MAX = 20;
const int INT_TEXT_MAX = 12;

const int READY = 0;
const int RACING = 1;
const int FINISHED = 2;
const int RETIRED = 3;

extern const char *ERR_ARGS;
extern const char *ERR_CMD;
extern const char *ERR_NUM;
extern const char *ERR_ID;
extern const char *ERR_RANGE;
extern const char *ERR_TIRE;
extern const char *ERR_STATE;
extern const char *ERR_DUP;
extern const char *ERR_FULL;
extern const char *ERR_NOENT;
extern const char *ERR_RETIRED;
extern const char *ERR_FINISHED;
extern const char *ERR_EMPTY;
extern const char *ERR_SURFACE;
extern const char *ERR_WEATHER;

struct Vehicle {
    std::string vid;
    std::string name;
    int power = 0;
    int mass = 0;
    int tire = 0;
    int damage = 0;
    int done = 0;
    int total_ms = 0;
    int status = READY;
};

struct Store {
    bool initialized = false;
    int surface = 0;
    int weather = 0;
    int length = 0;
    std::vector<Vehicle> vehicles;

    Store();
    void reset();
    int stage_seed() const;
    int segments_cap() const;
    int find(const std::string &vid) const;
    bool add(const Vehicle &vehicle);
    bool remove(const std::string &vid);
};

struct History {
    std::size_t limit;
    std::vector<Store> stack;

    explicit History(std::size_t cap = 32);
    std::size_t size() const;
    void push(const Store &store);
    void drop();
    int rollback(Store &store, int steps);
};

int seed_hash(const std::string &vid);

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, int &out);
bool in_range(int value, int low, int high);
bool parse_word(const std::string &text, int limit);
int lookup(const std::vector<std::string> &table, const std::string &word);
bool parse_count(const std::vector<std::string> &tokens, int least, int most);
int clamp(int value, int low, int high);

int grip_for(const Store &store, int tire);
int hazard_rate(const Store &store);
int lcg_next(int seed);
int segment_seed(const Store &store, const std::string &vid, int number);
int base_speed(int power, int mass);
std::vector<std::string> do_init(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::vector<std::string> do_add(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::vector<std::string> do_del(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::vector<std::string> do_run(Store &store, const std::vector<std::string> &tokens, bool &changed);

std::vector<std::string> do_undo(Store &store, History &history,
                                 const std::vector<std::string> &tokens, bool &changed);

std::string status_name(const Vehicle &vehicle);
bool is_active(const Vehicle &vehicle);
int progress(const Vehicle &vehicle, int cap);
std::string describe(const Vehicle &vehicle);
std::vector<std::string> do_query(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::vector<std::string> list_ready(const Store &store);
int retired_count(const Store &store);

struct RankKey {
    int kind;
    int first;
    int second;
    std::string vid;
};

RankKey rank_key(const Vehicle &vehicle);
bool rank_less(const Vehicle &left, const Vehicle &right);
std::vector<Vehicle> ordered(const Store &store);
std::vector<Vehicle> top_rows(const Store &store, int limit);
std::string format_row(int position, const Vehicle &vehicle);
std::vector<std::string> do_rank(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::vector<Vehicle> finished_rows(const Store &store);

struct TimeStats {
    int mean = 0;
    int median = 0;
    int best = 0;
    int worst = 0;
    std::string best_vid;
};

int count_status(const Store &store, int code);
int total_damage(const Store &store);
int floor_mean(const std::vector<int> &values);
int lower_median(const std::vector<int> &values);
TimeStats time_stats(const Store &store);
std::vector<std::string> format_stats(const Store &store);
std::vector<std::string> do_stats(Store &store, const std::vector<std::string> &tokens, bool &changed);
std::string summary(const Store &store);

#endif
