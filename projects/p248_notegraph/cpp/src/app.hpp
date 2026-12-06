#ifndef NOTEGRAPH_APP_HPP
#define NOTEGRAPH_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Node {
    std::string id;
    std::string title;
    std::string color;
    long long weight;
    Node() : weight(0) {}
};

struct Edge {
    std::string src;
    std::string dst;
    std::string label;
    long long weight;
    Edge() : weight(0) {}
};

struct Graph {
    std::map<std::string, Node> nodes;
    std::map<std::string, Edge> edges;
    std::map<std::string, std::vector<std::string> > out;
    std::map<std::string, int> indeg;

    void add_node(const std::string &id, const std::string &title,
                  const std::string &color, long long weight);
    void add_edge(const std::string &src, const std::string &dst,
                  const std::string &label, long long weight);
    bool remove_edge(const std::string &src, const std::string &dst);
    bool has_node(const std::string &id) const;
    bool has_edge(const std::string &src, const std::string &dst) const;
    std::vector<std::string> node_ids() const;
    std::vector<std::string> edge_keys() const;
    std::vector<std::string> incident_keys(const std::string &id) const;
    int degree(const std::string &id) const;
};

struct Op {
    std::string kind;
    std::string id;
    std::string src;
    std::string dst;
    std::string label;
    long long weight;
    Node node;
    std::vector<Edge> saved;
    Op() : weight(0) {}
};

struct History {
    std::vector<Op> stack;
    void record(const Op &op);
    std::string undo(Graph &graph);
};

std::string edge_key(const std::string &src, const std::string &dst);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &out);
bool valid_id(const std::string &text);
bool valid_title(const std::string &text);
bool valid_label(const std::string &text);
bool valid_color(const std::string &text);
bool clamp_int(const std::string &text, long long low, long long high, long long &out);

std::vector<std::string> create_node(Graph &graph, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> create_edge(Graph &graph, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> delete_node(Graph &graph, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> delete_edge(Graph &graph, History &history,
                                     const std::vector<std::string> &args);

std::vector<std::string> format_path(Graph &graph, const std::string &src,
                                     const std::string &dst);

std::vector<std::string> top_nodes(Graph &graph, long long k);

std::string stats_line(Graph &graph);

std::vector<std::string> handle(Graph &graph, History &history,
                                const std::vector<std::string> &tokens);
void run_stream(std::vector<std::string> &lines);

#endif
