#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace std;

struct Enemy {
    string id;
    int x;
    int y;
    int hp;
    int value;
    bool alive;
};

struct State {
    int tick;
    int width;
    int height;
    int px;
    int py;
    int hull;
    int fuel;
    int level;
    int score;
    int credits;
    int kills;
    int collisions;
    bool over;
    vector<Enemy> enemies;
};

struct Context {
    bool ready;
    State state;
    vector<State> hist;
};

struct Hit {
    int dist;
    string id;
    const Enemy *enemy;
};

const int HULL_START = 100;
const int HULL_CAP = 200;
const int FUEL_CAP = 300;
const int LEVEL_CAP = 5;
const int MAX_HISTORY = 256;
const int QUERY_RADIUS_MAX = 30;
const int RANK_MAX = 50;

vector<string> tokenize(const string &line);
bool parse_uint(const string &text, int &out);
bool parse_signed(const string &text, int &out);
bool parse_id(const string &text, string &out);
bool parse_sector(const string &text, int &out);
bool bounded(const string &text, int low, int high, int &out);
bool bounded_uint(const string &text, int low, int high, int &out);
string fail(const string &code);
string upper_text(string text);
int abs_int(int value);

State init_state(int width, int height, int fuel);
Enemy *find_enemy(State &state, const string &eid);
vector<Enemy *> alive_enemies(State &state);
int clamp_int(int value, int low, int high);
int count_alive(const State &state);

string op_spawn(State &state, vector<State> &hist, const vector<string> &args);
string op_move(State &state, vector<State> &hist, const vector<string> &args);
string op_fire(State &state, vector<State> &hist, const vector<string> &args);
string op_upgrade(State &state, vector<State> &hist, const vector<string> &args);

void history_record(vector<State> &hist, const State &state);
int history_depth(const vector<State> &hist);
string history_undo(vector<State> &hist, State &state);
void history_clear(vector<State> &hist);
bool history_peek_tick(const vector<State> &hist, int &out);

int chebyshev(int ax, int ay, int bx, int by);
bool in_radius(const Enemy &enemy, int cx, int cy, int radius);
vector<Hit> scan(State &state, int cx, int cy, int radius);
string op_query(State &state, const vector<string> &args);
Enemy *nearest(State &state, int cx, int cy);

int threat(const Enemy &enemy);
bool better(const Enemy &left, const Enemy &right);
vector<Enemy *> order(State &state);
string op_rank(State &state, const vector<string> &args);

int average(const vector<int> &values);
int median(const vector<int> &values);
int total_threat(State &state);
string stat_line(State &state);
string state_line(State &state);
string op_stats(State &state);
string op_state(State &state);

#endif
