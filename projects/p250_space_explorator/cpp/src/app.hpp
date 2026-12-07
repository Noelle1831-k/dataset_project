#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

using namespace std;

struct Body {
    string id;
    string name;
    string type;
    int dist;
    int radius;
    int moons;
};

struct HistEntry {
    string kind;
    string id;
    Body body;
    bool has_body;
};

struct Store {
    map<string, Body> bodies;
    vector<HistEntry> history;
};

const int MAX_BODIES = 256;
const int MAX_HISTORY = 2048;

vector<string> split_tokens(const string &line);
bool parse_int(const string &text, long long &out);
bool parse_range(const string &text, int low, int high, int &out);
bool valid_id(const string &text);
bool valid_name(const string &text);
bool valid_type(const string &text);
bool valid_field(const string &text);

Body build_body(const string &body_id, const string &name, const string &body_type,
                int dist, int radius, int moons);
Body snapshot(const Body &body);
bool insert_body(Store &state, const Body &body);
Body *find_body(Store &state, const string &body_id);
bool remove_body(Store &state, const string &body_id);
vector<string> sorted_ids(Store &state);

void record_add(Store &state, const string &body_id);
void record_update(Store &state, const Body &body);
void record_delete(Store &state, const Body &body);
int stack_depth(const Store &state);
string undo(Store &state);

string command_add(Store &state, const vector<string> &tokens);
string command_update(Store &state, const vector<string> &tokens);
string command_delete(Store &state, const vector<string> &tokens);

vector<string> list_rows(Store &state, const string &body_type, int max_dist,
                         bool has_max);
int score_of(const Body &body);
vector<string> top_rows(Store &state, const string &field, int limit);
vector<string> route_rows(Store &state, const string &start, int budget);

vector<string> stats_rows(Store &state);
map<string, int> type_histogram(Store &state);

#endif
