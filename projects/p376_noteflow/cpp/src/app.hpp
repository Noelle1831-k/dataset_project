#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

const int MAX_NOTES = 128;
const int HISTORY_LIMIT = 32;

struct Note {
    std::string id;
    std::string title;
    int template_id;
    int color_id;
    int font_id;
    int priority;
};

struct HistoryEntry {
    std::string act;
    std::string id;
    Note note;
    std::vector<std::string> neighbors;
    std::string a;
    std::string b;
    int prev;
};

struct FlowItem {
    std::string id;
    int depth;
    int score;
    int degree;
    int priority;
};

struct App {
    std::map<std::string, Note> notes;
    std::map<std::string, std::set<std::string>> links;
    std::vector<HistoryEntry> history;
};

extern const std::vector<std::string> TEMPLATES;
extern const std::vector<std::string> COLORS;
extern const std::vector<std::string> FONTS;
extern const std::vector<std::string> FIELDS;

void emit_error(const std::string &code);
std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int low, int high, int &out);
bool valid_id(const std::string &text);
bool valid_title(const std::string &text);
int enum_index(const std::string &text, const std::vector<std::string> &values);
int parse_depth(const std::string &text);
int parse_mode(const std::string &text);
bool validate_field(const std::string &field, const std::string &value,
                    int &numeric, std::string &error);

void store_init(App &app);
bool has_note(const App &app, const std::string &note_id);
const Note *get_note(const App &app, const std::string &note_id);
void add_note_raw(App &app, const Note &note);
void remove_note_raw(App &app, const std::string &note_id);
void set_link_raw(App &app, const std::string &first,
                  const std::string &second, int mode);
bool are_linked(const App &app, const std::string &first,
                const std::string &second);
std::vector<std::string> neighbors(const App &app, const std::string &note_id);
int degree(const App &app, const std::string &note_id);
int note_count(const App &app);
int edge_count(const App &app);
std::vector<std::string> sorted_ids(const App &app);
std::vector<Note> all_notes(const App &app);

void history_record(App &app, const HistoryEntry &entry);
void history_clear(App &app);
std::string undo_last(App &app);

void cmd_add(App &app, const std::vector<std::string> &args);
void cmd_edit(App &app, const std::vector<std::string> &args);
void cmd_remove(App &app, const std::vector<std::string> &args);
void cmd_link(App &app, const std::vector<std::string> &args);

int flow_score(const Note &note, int node_degree);
void sort_flow(std::vector<FlowItem> &items);
std::pair<std::string, int> pick_hub(
    const std::vector<std::pair<std::string, int>> &pairs);
std::vector<std::string> sort_ids(const std::vector<std::string> &ids);

std::vector<FlowItem> collect_flow(App &app, const std::string &origin,
                                   int depth);
void cmd_flow(App &app, const std::vector<std::string> &args);
int connected_components(const App &app);
std::vector<int> enum_counts(const std::vector<Note> &notes,
                             const std::string &field, int size);
void cmd_stats(App &app, const std::vector<std::string> &args);
