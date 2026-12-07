#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

const int MAX_ID_LEN = 23;
const int MAX_TITLE_LEN = 31;
const int MAX_TAGS = 4;
const int MAX_NOTEBOOKS = 50;
const int MAX_NOTES = 1024;
const int MAX_HISTORY = 1024;

const int KIND_CREATE = 0;
const int KIND_EDIT = 1;
const int KIND_DELETE = 2;

struct Notebook {
    string nb_id;
    string name;
    int capacity;
    int note_count;
};

struct Note {
    string note_id;
    string nb_id;
    string title;
    int body_len;
    int score;
    vector<string> tags;
    bool synced;
    bool alive;
};

struct Store {
    vector<Notebook> notebooks;
    vector<Note> notes;
    int rev;
    Store();
    Notebook *get_notebook(const string &id);
    int notebook_index(const string &id);
    bool has_note(const string &id);
    int note_index(const string &id);
    Note *get_note(const string &id);
    void add_notebook(const Notebook &notebook);
    void add_note(const Note &note);
    Note *remove_note(const string &id);
    void restore_note(const Note &note);
    void restore_fields(Note *note, const Note &snap);
    vector<Note *> alive_notes();
    int total_bytes();
};

struct HistoryRecord {
    int kind;
    Note snap;
};

struct History {
    vector<HistoryRecord> records;
    int limit;
    History();
    bool is_full() const;
    int depth() const;
    bool push_create(const Note &note);
    bool push_edit(const Note &before);
    bool push_delete(const Note &before);
    bool undo(int count, Store &state);
};

bool is_ident(const string &tok, int limit);
bool parse_int(const string &tok, int lo, int hi, int &value);
bool parse_tags(const string &tok, vector<string> &tags);
string tag_text(const vector<string> &tags);

vector<string> cmd_nb(Store &state, const vector<string> &args);
vector<string> cmd_note(Store &state, History &history, const vector<string> &args);
vector<string> cmd_edit(Store &state, History &history, const vector<string> &args);
vector<string> cmd_del(Store &state, History &history, const vector<string> &args);
vector<string> cmd_undo(Store &state, History &history, const vector<string> &args);
vector<string> cmd_sync(Store &state, const vector<string> &args);

vector<string> cmd_list(Store &state, const vector<string> &args);

bool compare_notes(const Note *a, const Note *b);
void sort_notes(vector<Note *> &notes);
vector<Note *> build_ranking(vector<Note *> notes, int limit);
vector<string> cmd_top(Store &state, const vector<string> &args);

pair<string, int> dominant_tag(const vector<Note *> &notes);
int score_median(vector<int> scores);
vector<string> cmd_stats(Store &state, const vector<string> &args);

vector<string> dispatch(Store &state, History &history, const vector<string> &tokens, bool &stop);

#endif
