#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

static const int MAX_TRACKS = 64;
static const int MAX_SAMPLES = 512;
static const int MAX_HISTORY = 256;
static const int MAX_PUSH = 32;
static const int AMP_MIN = -10000;
static const int AMP_MAX = 10000;
static const int MAX_DIGITS = 9;

struct Track {
    std::string id;
    std::string title;
    std::string style;
    int rate;
    int zoom;
    int pan;
    int rot;
    std::vector<int> samples;
};

struct Store {
    std::vector<Track> tracks;
};

struct Undo {
    std::string kind;
    std::string id;
    int prev;
    int zoom;
    int pan;
    int rot;
    Track snapshot;
};

struct Metrics {
    int count;
    int peak;
    long long energy;
    int mean;
    int rms;
    int zcr;
    int crest;
    int median;
};

struct Summary {
    long long energy;
    int peak;
    int rms;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool in_range(int value, int low, int high);
bool valid_id(const std::string &token);
bool valid_title(const std::string &token);
bool valid_style(const std::string &token);
int trunc_div(int num, int den);
long long isqrt_ll(long long value);

Track make_track(const std::string &tid, const std::string &title, int rate,
                 const std::string &style);
Track clone_track(const Track &track);
Track *get_track(Store &store, const std::string &tid);
bool has_track(const Store &store, const std::string &tid);
bool add_track(Store &store, const Track &track);
bool drop_track(Store &store, const std::string &tid);
bool amplitude_ok(int value);

void record_def(std::vector<Undo> &history, const std::string &tid);
void record_push(std::vector<Undo> &history, const std::string &tid, int prev);
void record_view(std::vector<Undo> &history, const std::string &tid, int zoom,
                 int pan, int rot);
void record_drop(std::vector<Undo> &history, const Track &track);
std::string undo(Store &store, std::vector<Undo> &history);

std::string op_def(Store &store, std::vector<Undo> &history,
                   const std::vector<std::string> &args);
std::string op_push(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args);
std::string op_view(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args);
std::string op_drop(Store &store, std::vector<Undo> &history,
                    const std::vector<std::string> &args);

Metrics compute_metrics(const Track &track);
char wave_char(int value);
std::string render_wave(const Track &track);

long long track_energy(const Track &track);
int track_peak(const Track &track);
std::vector<const Track *> ranked(const Store &store);
std::vector<std::pair<int, const Track *> > top_k(const Store &store, int k);
const Track *best_track(const Store &store);
Summary track_summary(const Track &track);

std::vector<std::string> show_lines(const Track &track);
std::string stats_line(const Store &store);

#endif
