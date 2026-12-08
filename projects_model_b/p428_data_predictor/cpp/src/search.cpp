#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::manhattan(const vector<i64> &feats, const Row &row) {
  i64 total = 0;
  for (size_t pos = 0; pos < feats.size(); pos += 1) {
    i64 delta = feats[pos] - row.feats[pos];
    total += delta < 0 ? -delta : delta;
  }
  return total;
}

vector<Neighbor> engine::rankNeighbors(const vector<i64> &feats, const vector<Row> &rows,
                                       int limit, int excludeIndex) {
  vector<Neighbor> candidates;
  for (const Row &row : rows) {
    if (row.index == excludeIndex) continue;
    Neighbor item;
    item.dist = manhattan(feats, row);
    item.label = row.label;
    item.index = row.index;
    candidates.push_back(item);
  }
  std::sort(candidates.begin(), candidates.end(), [](const Neighbor &left, const Neighbor &right) {
    if (left.dist != right.dist) return left.dist < right.dist;
    if (left.label != right.label) return left.label < right.label;
    return left.index < right.index;
  });
  if (limit < 0) limit = 0;
  if (candidates.size() > static_cast<size_t>(limit)) candidates.resize(static_cast<size_t>(limit));
  return candidates;
}

vector<Dataset *> engine::byErrorThenId(vector<Dataset *> datasets) {
  std::sort(datasets.begin(), datasets.end(), [](const Dataset *left, const Dataset *right) {
    if (left->maeBp != right->maeBp) return left->maeBp < right->maeBp;
    return left->ident < right->ident;
  });
  return datasets;
}
