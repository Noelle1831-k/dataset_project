#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

struct Item {
    int id;
    int parent;
    std::string name;
    int loc;
    int cc;
    int dup;
};

struct Snapshot {
    std::vector<Item> items;
};

struct UndoEntry {
    std::string action;
    Snapshot snapshot;
};

struct App {
    std::map<int, Item> items;
    std::vector<UndoEntry> undo;
};

std::vector<std::string> tokenize(const std::string &line);
std::string upper_copy(const std::string &text);
bool parse_int(const std::string &text, long long &value);
bool valid_name(const std::string &name);
int parse_metrics(const std::vector<std::string> &tokens, int start,
                  int &loc, int &cc, int &dup);

App new_state();
Item *get_item(App &state, int id);
const Item *get_item(const App &state, int id);
void delete_item(App &state, int id);
std::vector<int> children_of(const App &state, int id);
bool has_children(const App &state, int id);
int depth_of(const App &state, int id);
Snapshot snapshot(const App &state);
void restore(App &state, const Snapshot &snap);

std::string add_component(App &state, const std::vector<std::string> &tokens);
std::string update_component(App &state, const std::vector<std::string> &tokens);
std::string delete_component(App &state, const std::vector<std::string> &tokens);

void record(App &state, const std::string &action, const Snapshot &snap);
bool can_undo(const App &state);
std::string undo(App &state);

long long score_of(const App &state, const Item &item);
std::string risk_of(const App &state, const Item &item);
std::vector<Item> ranked(const App &state);
std::vector<std::string> top_command(App &state, const std::vector<std::string> &tokens);
std::vector<std::string> show_command(App &state, const std::vector<std::string> &tokens);
std::string recommendation(const App &state, const Item &item);
std::vector<std::string> stats_command(App &state, const std::vector<std::string> &tokens);

#endif
