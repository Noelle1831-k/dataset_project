#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool compareRank(const Threat& left, const Threat& right) {
  i64 left_risk = riskOf(left);
  i64 right_risk = riskOf(right);
  if (left_risk != right_risk) {
    return left_risk > right_risk;
  }
  return left.id < right.id;
}

}  // namespace

bool engine::matches(const Threat& threat, const string& status, int min_severity,
             int min_confidence, const string& source, bool has_source) {
  if (status != "ANY" && threat.status != status) {
    return false;
  }
  if (threat.severity < min_severity) {
    return false;
  }
  if (threat.confidence < min_confidence) {
    return false;
  }
  if (has_source && threat.source != source) {
    return false;
  }
  return true;
}

vector<Threat> engine::filterRecords(const vector<Threat>& records, const string& status,
                             int min_severity, int min_confidence,
                             const string& source, bool has_source, int limit) {
  vector<Threat> hits;
  for (const Threat& item : records) {
    if (matches(item, status, min_severity, min_confidence, source, has_source)) {
      hits.push_back(item);
    }
  }
  sort(hits.begin(), hits.end(), compareRank);
  if (static_cast<int>(hits.size()) > limit) {
    hits.resize(static_cast<size_t>(limit));
  }
  return hits;
}

vector<Threat> engine::topOpen(const vector<Threat>& records, int count) {
  vector<Threat> active;
  for (const Threat& item : records) {
    if (item.status == "OPEN") {
      active.push_back(item);
    }
  }
  sort(active.begin(), active.end(), compareRank);
  if (static_cast<int>(active.size()) > count) {
    active.resize(static_cast<size_t>(count));
  }
  return active;
}
