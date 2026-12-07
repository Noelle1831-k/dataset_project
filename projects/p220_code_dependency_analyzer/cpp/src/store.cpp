#include "app.hpp"

using namespace std;

int Store::node_count() const {
  return static_cast<int>(nodes.size());
}

int Store::edge_count() const {
  return static_cast<int>(edges.size());
}

int Store::find(int nid) const {
  for (size_t index = 0; index < nodes.size(); index += 1) {
    if (nodes[index].id == nid) {
      return static_cast<int>(index);
    }
  }
  return -1;
}

bool Store::has_node(int nid) const {
  return find(nid) >= 0;
}

Node *Store::get(int nid) {
  int index = find(nid);
  if (index < 0) {
    return NULL;
  }
  return &nodes[static_cast<size_t>(index)];
}

bool Store::add_node(const Node &node) {
  if (static_cast<int>(nodes.size()) >= MAX_NODES) {
    return false;
  }
  if (has_node(node.id)) {
    return false;
  }
  nodes.push_back(node);
  return true;
}

bool Store::restore_node(const Node &node) {
  if (has_node(node.id) || static_cast<int>(nodes.size()) >= MAX_NODES) {
    return false;
  }
  nodes.push_back(node);
  return true;
}

bool Store::drop_node(int nid) {
  int index = find(nid);
  if (index < 0) {
    return false;
  }
  nodes.erase(nodes.begin() + index);
  return true;
}

bool Store::has_edge(int src, int dst) const {
  for (size_t index = 0; index < edges.size(); index += 1) {
    if (edges[index].src == src && edges[index].dst == dst) {
      return true;
    }
  }
  return false;
}

bool Store::add_edge(int src, int dst) {
  if (has_edge(src, dst) || static_cast<int>(edges.size()) >= MAX_EDGES) {
    return false;
  }
  Edge edge;
  edge.src = src;
  edge.dst = dst;
  edges.push_back(edge);
  return true;
}

bool Store::drop_edge(int src, int dst) {
  for (size_t index = 0; index < edges.size(); index += 1) {
    if (edges[index].src == src && edges[index].dst == dst) {
      edges.erase(edges.begin() + static_cast<long>(index));
      return true;
    }
  }
  return false;
}

int Store::drop_incident(int nid) {
  vector<Edge> kept;
  int removed = 0;
  for (size_t index = 0; index < edges.size(); index += 1) {
    if (edges[index].src == nid || edges[index].dst == nid) {
      removed += 1;
    } else {
      kept.push_back(edges[index]);
    }
  }
  edges = kept;
  return removed;
}

vector<int> Store::outgoing(int nid) const {
  vector<int> result;
  for (size_t index = 0; index < edges.size(); index += 1) {
    if (edges[index].src == nid) {
      result.push_back(edges[index].dst);
    }
  }
  sort(result.begin(), result.end());
  return result;
}

vector<int> Store::incoming(int nid) const {
  vector<int> result;
  for (size_t index = 0; index < edges.size(); index += 1) {
    if (edges[index].dst == nid) {
      result.push_back(edges[index].src);
    }
  }
  sort(result.begin(), result.end());
  return result;
}

vector<int> Store::all_ids() const {
  vector<int> result;
  for (size_t index = 0; index < nodes.size(); index += 1) {
    result.push_back(nodes[index].id);
  }
  sort(result.begin(), result.end());
  return result;
}
