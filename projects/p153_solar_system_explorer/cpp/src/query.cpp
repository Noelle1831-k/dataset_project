#include "app.hpp"

vector<string> cmdList(Store &store, const vector<string> &args) {
  vector<Body> selected;
  if (args.empty()) {
    selected = store.sortedBodies();
  } else if (args.size() == 2 && args[0] == "KIND") {
    if (!validKind(args[1])) {
      return {"ERR BAD_KIND"};
    }
    vector<Body> all = store.sortedBodies();
    for (size_t i = 0; i < all.size(); i += 1) {
      if (all[i].kind == args[1]) {
        selected.push_back(all[i]);
      }
    }
  } else if (args.size() == 2 && args[0] == "PARENT") {
    if (!validId(args[1])) {
      return {"ERR BAD_ID"};
    }
    vector<Body> all = store.sortedBodies();
    for (size_t i = 0; i < all.size(); i += 1) {
      if (all[i].parent == args[1]) {
        selected.push_back(all[i]);
      }
    }
  } else {
    return {"ERR SYNTAX"};
  }
  vector<string> lines;
  for (size_t i = 0; i < selected.size(); i += 1) {
    lines.push_back(selected[i].row());
  }
  lines.push_back("COUNT " + to_string(selected.size()));
  return lines;
}

vector<string> cmdWindow(Store &store, const vector<string> &args) {
  if (args.size() != 3) {
    return {"ERR SYNTAX"};
  }
  const string &metric = args[0];
  if (!validMetric(metric)) {
    return {"ERR BAD_METRIC"};
  }
  ll lo = 0;
  ll hi = 0;
  if (!parseIntStrict(args[1], lo) || !parseIntStrict(args[2], hi)) {
    return {"ERR BAD_VALUE"};
  }
  if (lo > hi) {
    return {"ERR BAD_RANGE"};
  }
  vector<pair<ll, string> > pairs;
  for (size_t i = 0; i < store.bodies.size(); i += 1) {
    ll value = metricValue(store.bodies[i], metric);
    if (value < lo || value > hi) {
      continue;
    }
    pairs.push_back(make_pair(value, store.bodies[i].bid));
  }
  sort(pairs.begin(), pairs.end());
  vector<string> lines;
  vector<ll> values;
  for (size_t i = 0; i < pairs.size(); i += 1) {
    lines.push_back(pairs[i].second + " " + to_string(pairs[i].first));
    values.push_back(pairs[i].first);
  }
  lines.push_back(aggregateLine(values));
  return lines;
}
