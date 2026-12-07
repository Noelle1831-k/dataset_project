#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

const int MAX_ID = 1000000000;
const int MAX_LOC = 10000000;
const int MAX_NODES = 2048;
const int MAX_EDGES = 8192;
const int MAX_HISTORY = 20000;

struct Node {
  int id;
  std::string name;
  std::string kind;
  int loc;
};

struct Edge {
  int src;
  int dst;
};

struct RankEntry {
  int id;
  int score;
};

struct Store {
  std::vector<Node> nodes;
  std::vector<Edge> edges;
  int find(int nid) const;
  bool has_node(int nid) const;
  Node *get(int nid);
  bool add_node(const Node &node);
  bool restore_node(const Node &node);
  bool drop_node(int nid);
  bool has_edge(int src, int dst) const;
  bool add_edge(int src, int dst);
  bool drop_edge(int src, int dst);
  int drop_incident(int nid);
  std::vector<int> outgoing(int nid) const;
  std::vector<int> incoming(int nid) const;
  std::vector<int> all_ids() const;
  int node_count() const;
  int edge_count() const;
};

struct HistoryEntry {
  int kind;
  int a;
  int b;
  Node node;
  std::vector<Edge> edges;
};

struct History {
  std::vector<HistoryEntry> entries;
};

enum MutationStatus {
  M_OK = 0,
  M_DUP = 1,
  M_NOTFOUND = 2,
  M_NOEDGE = 3,
  M_FULL = 4,
  M_SELF = 5
};

enum HistoryKind {
  HIST_ADD = 1,
  HIST_DEL = 2,
  HIST_DEP = 3,
  HIST_UNDEP = 4
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, long long &out);
bool parse_positive(const std::string &text, int &out);
bool parse_loc(const std::string &text, int &out);
bool parse_kind(const std::string &text, std::string &out);
bool is_name(const std::string &text);

void history_init(History &history);
void history_record_add(History &history, int nid);
void history_record_del(History &history, const Node &node, const std::vector<Edge> &incident);
void history_record_dep(History &history, int src, int dst);
void history_record_undep(History &history, int src, int dst);
int history_undo(Store &store, History &history, int count);

MutationStatus insert_node(Store &store, History &history, int nid, const std::string &name,
                           const std::string &kind, int loc);
MutationStatus link_nodes(Store &store, History &history, int src, int dst);
MutationStatus unlink_nodes(Store &store, History &history, int src, int dst);
MutationStatus delete_node(Store &store, History &history, int nid, int &removed_edges);

std::vector<int> reverse_reach(const Store &store, int origin);
bool reaches(const Store &store, int start, int target);
std::vector<int> cycle_through(const Store &store, int start);
bool find_cycle(const Store &store, std::vector<int> &out);
int nodes_on_cycle(const Store &store);
std::vector<int> ids_of_kind(const Store &store, const std::string &kind);
bool compare_paths(const std::vector<int> &left, const std::vector<int> &right);

int impact_scores(const Store &store, const std::string *kind, std::vector<RankEntry> &out);
int rank_nodes(const Store &store, int k, const std::string *kind, std::vector<RankEntry> &out);

int longest_path(const Store &store);
int orphan_count(const Store &store);
int average_fanout_bp(const Store &store);
std::string stats_line(const Store &store);
std::string impact_line(int nid, const std::vector<int> &dependents);
std::string cycle_line(bool found, const std::vector<int> &cycle);
std::string rank_line(int k, const std::vector<RankEntry> &pairs);

#endif
