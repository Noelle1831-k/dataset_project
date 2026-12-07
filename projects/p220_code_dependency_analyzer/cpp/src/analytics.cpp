#include "app.hpp"

using namespace std;

static void degree_table(const Store &store, vector<int> &out_degree, vector<int> &in_degree) {
  vector<int> ids = store.all_ids();
  out_degree.assign(ids.size(), 0);
  in_degree.assign(ids.size(), 0);
  for (size_t index = 0; index < store.edges.size(); index += 1) {
    int src_slot = store.find(store.edges[index].src);
    int dst_slot = store.find(store.edges[index].dst);
    if (src_slot >= 0) {
      out_degree[static_cast<size_t>(src_slot)] += 1;
    }
    if (dst_slot >= 0) {
      in_degree[static_cast<size_t>(dst_slot)] += 1;
    }
  }
}

int longest_path(const Store &store) {
  vector<int> ids = store.all_ids();
  if (ids.empty()) {
    return 0;
  }
  int bound = static_cast<int>(ids.size());
  vector<int> best(bound, 1);
  int rounds = 0;
  while (rounds < bound) {
    bool changed = false;
    for (size_t index = 0; index < store.edges.size(); index += 1) {
      int src_slot = store.find(store.edges[index].src);
      int dst_slot = store.find(store.edges[index].dst);
      if (src_slot < 0 || dst_slot < 0) {
        continue;
      }
      int candidate = best[static_cast<size_t>(dst_slot)] + 1;
      if (candidate <= bound && best[static_cast<size_t>(src_slot)] < candidate) {
        best[static_cast<size_t>(src_slot)] = candidate;
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
    rounds += 1;
  }
  int maximum = 0;
  for (size_t index = 0; index < best.size(); index += 1) {
    if (best[index] > maximum) {
      maximum = best[index];
    }
  }
  return maximum;
}

int orphan_count(const Store &store) {
  vector<int> out_degree;
  vector<int> in_degree;
  degree_table(store, out_degree, in_degree);
  int total = 0;
  for (size_t index = 0; index < out_degree.size(); index += 1) {
    if (out_degree[index] == 0 && in_degree[index] == 0) {
      total += 1;
    }
  }
  return total;
}

int average_fanout_bp(const Store &store) {
  int nodes = store.node_count();
  if (nodes == 0) {
    return 0;
  }
  return (store.edge_count() * 10000) / nodes;
}

string stats_line(const Store &store) {
  char buffer[256];
  int nodes = store.node_count();
  int edges = store.edge_count();
  int orphans = orphan_count(store);
  int depth = longest_path(store);
  int avgfan = average_fanout_bp(store);
  int cyclic = nodes_on_cycle(store);
  snprintf(buffer, sizeof(buffer),
           "OK STATS nodes=%d edges=%d orphans=%d maxdepth=%d avgfan_bp=%d cyclic=%d",
           nodes, edges, orphans, depth, avgfan, cyclic);
  return string(buffer);
}

string impact_line(int nid, const vector<int> &dependents) {
  string line = "OK IMPACT " + to_string(nid) + " " + to_string(dependents.size());
  for (size_t index = 0; index < dependents.size(); index += 1) {
    line += " " + to_string(dependents[index]);
  }
  return line;
}

string cycle_line(bool found, const vector<int> &cycle) {
  if (!found) {
    return "OK CYCLE NONE";
  }
  string line = "OK CYCLE " + to_string(cycle.size());
  for (size_t index = 0; index < cycle.size(); index += 1) {
    line += " " + to_string(cycle[index]);
  }
  return line;
}

string rank_line(int k, const vector<RankEntry> &pairs) {
  string line = "OK RANK " + to_string(k) + " " + to_string(pairs.size());
  for (size_t index = 0; index < pairs.size(); index += 1) {
    line += " " + to_string(pairs[index].id) + ":" + to_string(pairs[index].score);
  }
  return line;
}
