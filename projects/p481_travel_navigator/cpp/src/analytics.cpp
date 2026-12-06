#include "app.hpp"

using namespace std;

int find_root(map<int, int> &parent, int node) {
  int root = node;
  while (parent[root] != root) {
    root = parent[root];
  }
  int cur = node;
  while (parent[cur] != root) {
    int next = parent[cur];
    parent[cur] = root;
    cur = next;
  }
  return root;
}

int component_count(const Store &store) {
  map<int, int> parent;
  for (map<int, Place>::const_iterator it = store.places.begin(); it != store.places.end(); it++) {
    parent[it->first] = it->first;
  }
  for (map<int, Route>::const_iterator it = store.routes.begin(); it != store.routes.end(); it++) {
    const Route &route = it->second;
    if (parent.find(route.src) == parent.end() || parent.find(route.dst) == parent.end()) {
      continue;
    }
    int left = find_root(parent, route.src);
    int right = find_root(parent, route.dst);
    if (left == right) {
      continue;
    }
    if (left < right) {
      parent[right] = left;
    } else {
      parent[left] = right;
    }
  }
  int roots = 0;
  for (map<int, int>::const_iterator it = parent.begin(); it != parent.end(); it++) {
    if (find_root(parent, it->first) == it->first) {
      roots += 1;
    }
  }
  return roots;
}

int mean_minutes(const Store &store) {
  long long total = 0;
  int count = 0;
  for (map<int, Route>::const_iterator it = store.routes.begin(); it != store.routes.end(); it++) {
    total += it->second.minutes;
    count += 1;
  }
  if (count == 0) {
    return 0;
  }
  return static_cast<int>(total / count);
}

string format_stats(const Store &store) {
  string line = "STATS places=" + to_string(store.place_count());
  line += " routes=" + to_string(store.route_count());
  line += " landmarks=" + to_string(store.landmark_count());
  line += " contacts=" + to_string(store.contact_count());
  line += " components=" + to_string(component_count(store));
  line += " avgmin=" + to_string(mean_minutes(store));
  return line;
}
