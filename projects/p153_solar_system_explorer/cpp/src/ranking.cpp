#include "app.hpp"

vector<string> cmdTopk(Store &store, const vector<string> &args) {
  if (args.size() != 2) {
    return {"ERR SYNTAX"};
  }
  const string &metric = args[0];
  if (!validMetric(metric)) {
    return {"ERR BAD_METRIC"};
  }
  ll k = 0;
  if (!parseIntStrict(args[1], k)) {
    return {"ERR BAD_VALUE"};
  }
  if (k < 1 || k > MAX_K) {
    return {"ERR LIMIT"};
  }
  vector<pair<ll, string> > ranked;
  for (size_t i = 0; i < store.bodies.size(); i += 1) {
    ranked.push_back(make_pair(metricValue(store.bodies[i], metric), store.bodies[i].bid));
  }
  sort(ranked.begin(), ranked.end(), [](const pair<ll, string> &left, const pair<ll, string> &right) {
    if (left.first != right.first) {
      return left.first > right.first;
    }
    return left.second < right.second;
  });
  size_t emitted = ranked.size();
  if (static_cast<size_t>(k) < emitted) {
    emitted = static_cast<size_t>(k);
  }
  vector<string> lines;
  size_t index = 0;
  while (index < emitted) {
    lines.push_back(to_string(index + 1) + " " + ranked[index].second + " " +
                    to_string(ranked[index].first));
    index += 1;
  }
  lines.push_back("END " + to_string(emitted));
  return lines;
}
