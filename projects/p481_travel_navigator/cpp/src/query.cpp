#include "app.hpp"

#include <algorithm>
#include <functional>
#include <queue>
#include <tuple>

using namespace std;

map<int, vector<pair<int, int>>> build_adjacency(const Store &store) {
  map<int, vector<pair<int, int>>> adj;
  for (map<int, Place>::const_iterator it = store.places.begin(); it != store.places.end(); it++) {
    adj[it->first] = vector<pair<int, int>>();
  }
  for (map<int, Route>::const_iterator it = store.routes.begin(); it != store.routes.end(); it++) {
    const Route &route = it->second;
    if (adj.find(route.src) == adj.end() || adj.find(route.dst) == adj.end()) {
      continue;
    }
    adj[route.src].push_back(make_pair(route.dst, route.minutes));
    adj[route.dst].push_back(make_pair(route.src, route.minutes));
  }
  return adj;
}

Graph shortest_paths(const Store &store, int start) {
  Graph graph;
  for (map<int, Place>::const_iterator it = store.places.begin(); it != store.places.end(); it++) {
    graph.dist[it->first] = INF_DIST;
    graph.hops[it->first] = 1 << 30;
    graph.prev[it->first] = 0;
  }
  if (graph.dist.find(start) == graph.dist.end()) {
    return graph;
  }
  map<int, vector<pair<int, int>>> adj = build_adjacency(store);
  graph.dist[start] = 0;
  graph.hops[start] = 0;
  priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>,
                 greater<tuple<long long, int, int>>> heap;
  heap.push(make_tuple(0LL, 0, start));
  while (!heap.empty()) {
    tuple<long long, int, int> top = heap.top();
    heap.pop();
    long long cur = get<0>(top);
    int used = get<1>(top);
    int node = get<2>(top);
    if (cur > graph.dist[node] || (cur == graph.dist[node] && used > graph.hops[node])) {
      continue;
    }
    const vector<pair<int, int>> &edges = adj[node];
    for (size_t i = 0; i < edges.size(); i += 1) {
      int nxt = edges[i].first;
      int weight = edges[i].second;
      long long nd = cur + weight;
      int nh = used + 1;
      bool better = nd < graph.dist[nxt] || (nd == graph.dist[nxt] && nh < graph.hops[nxt]);
      if (better) {
        graph.dist[nxt] = nd;
        graph.hops[nxt] = nh;
        graph.prev[nxt] = node;
        heap.push(make_tuple(nd, nh, nxt));
      } else if (nd == graph.dist[nxt] && nh == graph.hops[nxt] && node < graph.prev[nxt]) {
        graph.prev[nxt] = node;
      }
    }
  }
  return graph;
}

string format_route(Store &store, int src, int dst) {
  if (src == dst) {
    return "ROUTE 0 0 " + to_string(src);
  }
  Graph graph = shortest_paths(store, src);
  if (graph.dist[dst] >= INF_DIST) {
    return "ERR NO_PATH";
  }
  vector<int> path;
  int node = dst;
  int guard = 0;
  while (node != 0 && guard <= store.place_count() + 1) {
    path.push_back(node);
    if (node == src) {
      break;
    }
    node = graph.prev[node];
    guard += 1;
  }
  if (path.empty() || path.back() != src) {
    return "ERR NO_PATH";
  }
  reverse(path.begin(), path.end());
  string body;
  for (size_t i = 0; i < path.size(); i += 1) {
    if (i > 0) {
      body += " ";
    }
    body += to_string(path[i]);
  }
  return "ROUTE " + to_string(graph.dist[dst]) + " " + to_string(graph.hops[dst]) + " " + body;
}

string format_nearby(Store &store, int pid, int k) {
  Graph graph = shortest_paths(store, pid);
  vector<pair<long long, int>> found;
  for (map<int, long long>::const_iterator it = graph.dist.begin(); it != graph.dist.end(); it++) {
    if (it->first == pid) {
      continue;
    }
    if (it->second < INF_DIST) {
      found.push_back(make_pair(it->second, it->first));
    }
  }
  sort(found.begin(), found.end());
  if (static_cast<int>(found.size()) > k) {
    found.resize(k);
  }
  if (found.empty()) {
    return "NEARBY 0";
  }
  string body;
  for (size_t i = 0; i < found.size(); i += 1) {
    if (i > 0) {
      body += " ";
    }
    body += to_string(found[i].second) + ":" + to_string(found[i].first);
  }
  return "NEARBY " + to_string(found.size()) + " " + body;
}
