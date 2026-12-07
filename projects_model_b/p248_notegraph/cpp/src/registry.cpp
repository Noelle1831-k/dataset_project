#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add_node(const Node &node) {
  if (nodes.count(node.id) != 0) {
    throw CliError(Status::Exists);
  }
  nodes[node.id] = node;
}

void Registry::add_edge(const Edge &edge) {
  pair<string, string> key(edge.src, edge.dst);
  if (edges.count(key) != 0) {
    throw CliError(Status::Exists);
  }
  if (nodes.count(edge.src) == 0 || nodes.count(edge.dst) == 0) {
    throw CliError(Status::NotFound);
  }
  edges[key] = edge;
}

int Registry::remove_node(const string &id) {
  auto node = nodes.find(id);
  if (node == nodes.end()) {
    throw CliError(Status::NotFound);
  }
  nodes.erase(node);
  int removed = 0;
  for (auto it = edges.begin(); it != edges.end();) {
    if (it->second.src == id || it->second.dst == id) {
      it = edges.erase(it);
      removed += 1;
    } else {
      ++it;
    }
  }
  return removed;
}

int Registry::node_count() const {
  return static_cast<int>(nodes.size());
}

int Registry::edge_count() const {
  return static_cast<int>(edges.size());
}

Incident Registry::incident_weights(const string &id) const {
  Incident result;
  for (const auto &entry : edges) {
    const Edge &edge = entry.second;
    if (edge.dst == id) {
      result.incoming += 1;
      result.in_weight += edge.weight;
    }
    if (edge.src == id) {
      result.outgoing += 1;
      result.out_weight += edge.weight;
    }
  }
  return result;
}

Influence Registry::influence(const Node &node) const {
  Incident counts = incident_weights(node.id);
  Influence result;
  result.score = static_cast<i64>(node.weight) * 2 + counts.in_weight + counts.out_weight;
  result.incoming = counts.incoming;
  result.outgoing = counts.outgoing;
  return result;
}

Registry Registry::clone() const {
  return *this;
}

void Registry::restore(const Registry &snapshot) {
  nodes = snapshot.nodes;
  edges = snapshot.edges;
}
