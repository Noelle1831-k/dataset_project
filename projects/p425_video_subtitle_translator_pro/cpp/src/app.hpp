#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

struct Cue {
    int index;
    int start;
    int end;
    string text;
    string trans;
    string status;

    Cue(int idx, int s, int e, const string &txt, const string &tr, const string &st);
    string current_text() const;
    int duration() const;
};

struct Snap {
    int index;
    int start;
    int end;
    string text;
    string trans;
    string status;
};

struct Video {
    string vid;
    string src;
    string dst;
    int dur;
    vector<Cue> cues;

    Video(const string &id, const string &s, const string &d, int length);
    Cue *find(int index);
    int count() const;
    vector<Cue *> sorted_cues();
    int span_start();
    int span_end();
};

struct Record {
    string op;
    string vid;
    vector<Snap> before;
    vector<Snap> after;
};

struct AppState {
    vector<Video> videos;
    vector<Record> history;
};

bool is_digit(char ch);
void tokenize(const string &line, vector<string> &out);
bool parse_int(const string &tok, long long &out);
bool parse_index(const string &tok, int &out);
bool valid_id(const string &tok);
bool valid_lang(const string &tok);
bool valid_text(const string &text);
bool parse_text(const vector<string> &tokens, size_t start, string &out);

Video *lookup(AppState &state, const string &vid);
Video *create_video(AppState &state, const string &vid, const string &src, const string &dst, int dur);
bool insert_cue(Video &video, const Cue &cue);
bool remove_cue(Video &video, int index);
Snap snapshot(const Cue &cue);
void restore(Video &video, const Snap &snap);
bool cue_less(const Cue &a, const Cue &b);

vector<string> err_line(const string &code);

vector<string> do_setup(AppState &state, const vector<string> &args);
vector<string> do_add(AppState &state, const vector<string> &args);
vector<string> do_trans(AppState &state, const vector<string> &args);
vector<string> do_edit(AppState &state, const vector<string> &args);
vector<string> do_del(AppState &state, const vector<string> &args);
vector<string> do_auto(AppState &state, const vector<string> &args);
string translate_text(const string &text, const string &dst);
int hash_word(const string &word);

void push_record(AppState &state, const Record &record);
bool undo_video(AppState &state, const string &vid, string &op, int &affected);

vector<string> run_query(AppState &state, const vector<string> &args);
string cue_line(const Cue &cue);
bool intersects(const Cue &cue, int low, int high);

int cue_chars(const Cue &cue);
int cue_risk(const Cue &cue);
vector<string> run_rank(AppState &state, const vector<string> &args);

string fmt_time(int ms, bool comma);
vector<string> run_stats(AppState &state, const vector<string> &args);
vector<string> run_export(AppState &state, const vector<string> &args);

int run_cli();

#endif
