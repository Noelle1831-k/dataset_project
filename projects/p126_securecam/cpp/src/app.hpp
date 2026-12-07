#ifndef SECURECAM_APP_HPP
#define SECURECAM_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

const int MAX_CAMS = 128;
const int MAX_EVENTS = 2000;
const int MAX_HISTORY = 64;
const int ID_MAX_LEN = 32;
const int INT_ABS_LIMIT = 1000000000;

extern const char *STATE_ALERT;
extern const char *STATE_WARN;
extern const char *STATE_OK;

struct ParsedInt {
    bool ok;
    int value;
};

struct Bounded {
    bool ok;
    int value;
    std::string code;
};

struct Camera {
    std::string cid;
    std::string zone;
    int tier;
    int bitrate;
    int retention;
    int active;
    int alerts;
    int warns;
    int sev_sum;

    Camera();
    Camera(const std::string &id, const std::string &zn, int tr, int br,
           int rt, int ac);
    long long footprint() const;
};

struct Snapshot {
    std::map<std::string, Camera> cams;
    std::vector<int> events;
};

struct State {
    std::map<std::string, Camera> cams;
    std::vector<int> events;
    std::vector<Snapshot> history;

    State();
    int count() const;
    bool add(const Camera &cam);
    bool drop(const std::string &cid);
    bool append_event(Camera &cam, int severity);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

std::vector<std::string> tokenize(const std::string &line);
bool is_valid_id(const std::string &text);
bool is_valid_kind(const std::string &text);
ParsedInt parse_int(const std::string &text);
bool in_range(int value, int low, int high);
Bounded parse_bounded(const std::string &text, int low, int high);

std::string cam_state(const Camera &cam);
Camera *find_cam(State &state, const std::string &cid);

std::vector<std::string> do_add(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> do_update(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> do_del(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> do_event(State &state, const std::vector<std::string> &tokens);

void push_history(State &state);
int history_depth(const State &state);
std::vector<std::string> do_undo(State &state, const std::vector<std::string> &tokens);
const Snapshot *peek_history(const State &state);

std::string cam_line(const Camera &cam);
std::vector<Camera> ordered_cams(State &state);
std::vector<std::string> do_query(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> do_rank(State &state, const std::vector<std::string> &tokens);
std::vector<std::string> do_stats(State &state, const std::vector<std::string> &tokens);

int risk_score(const Camera &cam);
long long footprint_total(State &state);
int lower_median(const std::vector<int> &values);

typedef std::vector<std::string> (*Handler)(State &, const std::vector<std::string> &);

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens);
#endif
