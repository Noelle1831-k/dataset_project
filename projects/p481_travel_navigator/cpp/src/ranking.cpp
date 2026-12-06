#include "app.hpp"

#include <algorithm>

using namespace std;

map<int, int> reachable_counts(Store &store) {
  map<int, int> counts;
  for (map<int, Place>::const_iterator it = store.places.begin(); it != store.places.end(); it++) {
    int pid = it->first;
    Graph graph = shortest_paths(store, pid);
    int total = 0;
    for (map<int, long long>::const_iterator dit = graph.dist.begin(); dit != graph.dist.end(); dit++) {
      if (dit->first != pid && dit->second < INF_DIST) {
        total += 1;
      }
    }
    counts[pid] = total;
  }
  return counts;
}

string format_rank(Store &store, int limit) {
  if (store.places.empty()) {
    return "RANK 0";
  }
  map<int, int> reach = reachable_counts(store);
  vector<tuple<int, int, int, int>> rows;
  for (map<int, Place>::const_iterator it = store.places.begin(); it != store.places.end(); it++) {
    int pid = it->first;
    int landmark = it->second.landmark;
    int degree = store.degree(pid);
    rows.push_back(make_tuple(-reach[pid], -landmark, -degree, pid));
  }
  sort(rows.begin(), rows.end());
  if (static_cast<int>(rows.size()) > limit) {
    rows.resize(limit);
  }
  string body;
  for (size_t i = 0; i < rows.size(); i += 1) {
    if (i > 0) {
      body += " ";
    }
    body += to_string(get<3>(rows[i])) + ":" + to_string(-get<0>(rows[i]));
  }
  return "RANK " + to_string(rows.size()) + " " + body;
}
