#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <map>
#include <iostream>

struct Node {
    int id;
    std::string name;
    int cost;
    int power;
    int prereq;
    bool learned;
    int order;
};

struct Record {
    std::string kind;
    int id;
    int cost;
    int power;
    Node node;
};

struct Store {
    bool initialized;
    std::string label;
    int total;
    std::map<int, Node> nodes;
    int next_order;
    std::vector<Record> history;
};

extern Store g_store;

namespace parser {
std::vector<std::string> split_line(const std::string &line);
int parse_range(const std::string &text, int low, int high);
bool valid_name(const std::string &text);
}

namespace store {
void reset_store(Store &state, const std::string &label, int points);
Node *find_node(Store &state, int node_id);
int node_count(const Store &state);
int learned_count(const Store &state);
int used_points(const Store &state);
int remaining_points(const Store &state);
Node node_record(const Node &node);
}

namespace mutations {
std::string add_node(Store &state, int node_id, const std::string &name,
                     int cost, int power, int prereq);
std::string update_node(Store &state, int node_id, int cost, int power);
std::string remove_node(Store &state, int node_id);
std::string learn_node(Store &state, int node_id);
std::vector<Node> ready_nodes(Store &state);
}

namespace history {
void push(Store &state, const Record &record);
int depth(const Store &state);
bool undo(Store &state, std::string &kind, int &node_id);
void clear(Store &state);
}

namespace query {
std::string format_node(const Node &node);
std::vector<Node> scan_all(Store &state);
std::vector<Node> scan_cost(Store &state, int low, int high);
std::vector<Node> scan_name(Store &state, const std::string &text);
std::string execute(Store &state, const std::vector<std::string> &args,
                    std::vector<std::string> &lines);
}

namespace ranking {
std::vector<Node> rank_learned(const Store &state, int limit);
int strongest_two(const Store &state);
}

namespace analytics {
int median_power(const Store &state);
int average_power(const Store &state);
long long score(const Store &state);
std::string report(const Store &state);
}

#endif
