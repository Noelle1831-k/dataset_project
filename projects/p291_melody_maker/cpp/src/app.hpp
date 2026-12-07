#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_EVENTS = 256;
const int MAX_HIST = 512;
const int PITCH_MIN = 0;
const int PITCH_MAX = 127;
const int DUR_MIN = 10;
const int DUR_MAX = 60000;
const int VEL_MIN = 1;
const int VEL_MAX = 127;
const long long SCALE_BONUS = 1500;

struct Note {
    std::string id;
    int pitch;
    int dur;
    int vel;
};

struct Style {
    const char *name;
    int tempo;
    unsigned mask;
};

extern const Style STYLES[5];
extern const int STYLE_COUNT;

struct Store {
    std::vector<Note> events;
    int style_idx;
};

struct Op {
    int kind;
    std::string sid;
    std::string field;
    int old_v;
    int new_v;
    int pos;
    Note note;
    bool has_note;
    int style_idx;
};

struct History {
    std::vector<Op> ops;
};

struct RankRow {
    std::string id;
    long long score;
};

struct SelectResult {
    int code;
    std::vector<int> rows;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool valid_id(const std::string &tok);
std::string upper(const std::string &tok);

void store_init(Store &st);
int store_find(const Store &st, const std::string &sid);
Note *store_get(Store &st, const std::string &sid);
int store_append(Store &st, const Note &note);
int store_insert(Store &st, int pos, const Note &note);
bool store_remove(Store &st, int pos);
int style_index(const std::string &name);
const char *style_name(const Store &st);
int style_tempo(const Store &st);
unsigned style_mask(const Store &st);

void history_record(History &hist, const Op &op);
int history_depth(const History &hist);
std::string history_undo(Store &st, History &hist);
std::string apply_inverse(Store &st, const Op &op);

std::string mut_load(Store &st, History &hist, const std::string &style_tok);
std::string mut_add(Store &st, History &hist, const std::string &sid, const std::string &pitch_tok,
                    const std::string &dur_tok, const std::string &vel_tok);
std::string mut_set(Store &st, History &hist, const std::string &sid, const std::string &field_tok,
                    const std::string &value_tok);
std::string mut_del(Store &st, History &hist, const std::string &sid);
std::string mut_copy(Store &st, History &hist, const std::string &sid, const std::string &new_id);

SelectResult query_select(const Store &st, bool filtered, const std::string &lo_tok, const std::string &hi_tok);
std::string query_render(const Store &st, const std::vector<int> &rows);

bool in_scale(const Store &st, int pitch);
long long note_score(const Store &st, const Note &note);
std::vector<RankRow> rank_notes(const Store &st, int k);

long long median_of(std::vector<int> values);
std::string stats_line(const Store &st);

std::string dispatch(Store &st, History &hist, const std::vector<std::string> &tokens);

#endif
