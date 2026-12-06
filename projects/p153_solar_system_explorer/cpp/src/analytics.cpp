#include "app.hpp"

ll medianOfSorted(const vector<ll> &values) {
  size_t count = values.size();
  if (count == 0) {
    return 0;
  }
  size_t mid = count / 2;
  if (count % 2 == 1) {
    return values[mid];
  }
  return (values[mid - 1] + values[mid]) / 2;
}

ll meanOf(const vector<ll> &values) {
  if (values.empty()) {
    return 0;
  }
  ll total = 0;
  for (size_t i = 0; i < values.size(); i += 1) {
    total += values[i];
  }
  return total / static_cast<ll>(values.size());
}

string aggregateLine(const vector<ll> &values) {
  vector<ll> ordered = values;
  sort(ordered.begin(), ordered.end());
  if (ordered.empty()) {
    return "AGG count=0 sum=0 min=0 max=0 mean=0 median=0";
  }
  ll total = 0;
  for (size_t i = 0; i < ordered.size(); i += 1) {
    total += ordered[i];
  }
  return "AGG count=" + to_string(ordered.size()) +
         " sum=" + to_string(total) +
         " min=" + to_string(ordered.front()) +
         " max=" + to_string(ordered.back()) +
         " mean=" + to_string(total / static_cast<ll>(ordered.size())) +
         " median=" + to_string(medianOfSorted(ordered));
}

vector<string> cmdStats(Store &store) {
  vector<string> lines;
  vector<string> kinds;
  for (int i = 0; i < KIND_COUNT; i += 1) {
    kinds.push_back(KIND_NAMES[i]);
  }
  sort(kinds.begin(), kinds.end());
  for (size_t i = 0; i < kinds.size(); i += 1) {
    int count = 0;
    for (size_t j = 0; j < store.bodies.size(); j += 1) {
      if (store.bodies[j].kind == kinds[i]) {
        count += 1;
      }
    }
    if (count > 0) {
      lines.push_back("KIND " + kinds[i] + " " + to_string(count));
    }
  }
  vector<Body> bodies = store.sortedBodies();
  ll totalRadius = 0;
  vector<ll> distances;
  string deepest = "-";
  int best = -1;
  for (size_t i = 0; i < bodies.size(); i += 1) {
    totalRadius += bodies[i].radius;
    distances.push_back(bodies[i].distance);
    int depth = store.depth(bodies[i].bid);
    if (depth > best) {
      best = depth;
      deepest = bodies[i].bid;
    }
  }
  vector<ll> sortedDistances = distances;
  sort(sortedDistances.begin(), sortedDistances.end());
  lines.push_back("TOTAL bodies=" + to_string(bodies.size()) +
                  " radius=" + to_string(totalRadius) +
                  " distance_mean=" + to_string(meanOf(distances)) +
                  " distance_median=" + to_string(medianOfSorted(sortedDistances)) +
                  " deepest=" + deepest);
  return lines;
}
