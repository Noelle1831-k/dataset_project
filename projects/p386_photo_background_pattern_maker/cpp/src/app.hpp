#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const int MAX_LAYERS = 32;
const int MAX_ELEMS = 128;
const int MAX_HISTORY = 64;
const long long HASH_MOD = 1000000007LL;

struct Layer {
    int id;
    int style;
    long long color;
    int size;
    int opacity;
    int repeat;
};

struct Elem {
    int id;
    int layer;
    int x;
    int y;
    int w;
    int h;
};

struct UndoEntry {
    string kind;
    int id;
    int x;
    int y;
    int pos;
    Layer layer;
    Elem elem;
    vector<Elem> elems;
    vector<int> positions;
};

struct App {
    int w = 0;
    int h = 0;
    bool active = false;
    vector<Layer> layers;
    vector<Elem> elems;
    vector<UndoEntry> history;
};

vector<string> tokenize(const string &line);
bool parse_int(const string &tok, long long &out);
int parse_style(const string &tok);
bool parse_color(const string &tok, long long &out);
long long hash_token(const string &tok);
bool in_range(long long value, int low, int high);

int find_layer(const App &app, int lid);
int find_elem(const App &app, int eid);
bool add_layer(App &app, const Layer &layer);
bool add_elem(App &app, const Elem &elem);
void insert_layer(App &app, int pos, const Layer &layer);
void insert_elem(App &app, int pos, const Elem &elem);
bool remove_elem(App &app, int eid);
int remove_layer(App &app, int lid);

vector<Elem> elems_for_layer(const App &app, int lid);
bool fits_canvas(const App &app, int x, int y, int w, int h);
int max_elem_width(const App &app);
int style_count(const App &app);
long long pattern_axis(int extent, int size, int gap);
long long pattern_area(const Layer &layer, int width, int height);
long long union_area(const vector<Elem> &rects);

long long net_area(App &app, const Layer &layer);
long long layer_score(App &app, const Layer &layer);
long long total_net(App &app);
long long median_score(App &app);
long long hash_feed(long long h, long long value);
long long digest(const App &app);
string report_line(App &app);
vector<string> handle_report(App &app, const vector<string> &toks);

void push_entry(App &app, const UndoEntry &entry);
void record_layer_add(App &app, const Layer &layer);
void record_elem_add(App &app, const Elem &elem);
void record_move(App &app, const Elem &elem, int ox, int oy);
void record_elem_del(App &app, const Elem &elem, int pos);
void record_layer_del(App &app, const Layer &layer, int pos, const vector<Elem> &elems, const vector<int> &positions);
bool undo(App &app, string &label);
vector<string> handle_undo(App &app, const vector<string> &toks);

vector<string> cmd_init(App &app, const vector<string> &toks);
vector<string> cmd_layer(App &app, const vector<string> &toks);
vector<string> cmd_elem(App &app, const vector<string> &toks);
vector<string> cmd_move(App &app, const vector<string> &toks);
vector<string> cmd_del(App &app, const vector<string> &toks);

vector<string> handle_rank(App &app, const vector<string> &toks);

vector<string> dispatch(App &app, const vector<string> &toks);
void run();
