#ifndef APP_HPP
#define APP_HPP
/* Shared declarations for the video caption engine modules. */

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const int MAX_VIDEOS = 64;
const int MAX_SEGMENTS = 32;
const int CAPTION_LOCK = 1;
const int ID_MAX = 16;
const int LANG_MIN = 2;
const int LANG_MAX = 3;
const int TEXT_MAX = 200;
const int WORD_MAX = 40;
const long long DUR_MIN = 1000;
const long long DUR_MAX = 36000000;
const long long BASE_MIN = 0;
const long long BASE_MAX = 10000;
const long long SEG_MIN_MS = 100;
const long long INT_LIMIT = 1000000000000LL;
const int CHARS_PER_SEC = 18;
const long long FIT_FULL = 10000;
const long long TOP_LIMIT = 50;
const int UNDO_LIMIT = 64;

struct Segment {
    long long start;
    long long end;
    string text;
};

struct Cue {
    long long seg;
    long long start;
    long long end;
    long long line;
    string text;
};

struct Video {
    string vid;
    long long dur;
    string lang;
    long long base;
    vector<Segment> segs;
    bool generated;
    long long score;
    long long lines;
    vector<Cue> cues;
};

struct Store {
    map<string, Video> videos;
};

struct History {
    int limit;
    vector<Store> frames;
};

struct BuildResult {
    vector<Cue> cues;
    long long score;
    long long lines;
};

struct Metrics {
    long long videos;
    long long generated;
    long long segs;
    long long dur;
    long long mean;
    long long median;
    long long over;
    long long words;
};

/* parser.cpp */
vector<string> tokenize(const string &line);
bool parse_int(const string &tok, long long &out);
bool parse_ranged(const string &tok, long long lo, long long hi, long long &out);
bool valid_id(const string &tok);
bool valid_lang(const string &tok);
bool valid_word(const string &tok);
bool parse_words(const vector<string> &tokens, int from, string &out);
bool parse_selector(const string &tok, string &out);

/* store.cpp */
long long seg_count(const Video &video);
vector<Segment> sorted_segs(const Video &video);
Store new_store();
long long store_count(const Store &store);
bool store_at_capacity(const Store &store);
bool store_has(const Store &store, const string &vid);
Video *store_get(Store &store, const string &vid);
const Video *store_get(const Store &store, const string &vid);
void store_put(Store &store, const Video &video);
bool store_drop(Store &store, const string &vid);
vector<string> store_ids(const Store &store);
vector<Video> all_videos(const Store &store);
Video clone_video(const Video &video);
Store clone_store(const Store &store);
long long restore_store(Store &store, const Store &snapshot);

/* history.cpp */
void history_init(History &history);
int history_depth(const History &history);
int history_push(History &history, const Store &store);
int history_discard(History &history);
int history_undo(History &history, Store &store);
vector<string> handle_undo(Store &store, History &history);

/* mutations.cpp */
vector<string> handle_add(Store &store, const vector<string> &args);
vector<string> handle_seg(Store &store, const vector<string> &args);
vector<string> handle_gen(Store &store, const vector<string> &args);
vector<string> handle_del(Store &store, const vector<string> &args);
vector<string> apply_mutation(Store &store, History &history, const string &cmd,
                              const vector<string> &args);

/* query.cpp */
bool matches(const Video &video, const string &selector, long long minimum);
vector<Video> scan_range(const Store &store, const string &selector, long long minimum);
long long segment_window(const Video &video, long long lo, long long hi);
string format_video(const Video &video);
vector<string> handle_list(Store &store, const vector<string> &args);

/* ranking.cpp */
long long char_budget(long long ms);
vector<string> wrap_words(const string &text, long long budget);
long long segment_confidence(long long base, long long chars, long long budget);
BuildResult build_captions(const Video &video);
vector<Video> rank_videos(const Store &store, long long k);
vector<string> handle_top(Store &store, const vector<string> &args);

/* analytics.cpp */
Metrics summarise(const Store &store);
string format_stats(const Metrics &metrics);
vector<string> handle_stats(Store &store, const vector<string> &args);

/* main.cpp */
vector<string> dispatch(Store &store, History &history, const string &cmd,
                        const vector<string> &args);
int run_engine();

#endif
