#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::predictValue(const vector<Neighbor> &neighbors) {
  i64 total = 0;
  int count = 0;
  for (const Neighbor &item : neighbors) {
    total += item.label;
    count += 1;
  }
  return roundHalfAway(total, count);
}

i64 engine::maeBasisPoints(i64 totalError, int samples) {
  if (samples <= 0) return 0;
  return roundHalfAway(totalError * 10000, samples);
}

i64 engine::totalDistance(const vector<Neighbor> &neighbors) {
  i64 total = 0;
  for (const Neighbor &item : neighbors) total += item.dist;
  return total;
}

string engine::formatRank(int position, const Dataset &dataset) {
  std::ostringstream out;
  out << "RANK " << position << " id=" << dataset.ident << " mae_bp=" << dataset.maeBp
      << " exact=" << dataset.exact << " samples=" << dataset.rows.size();
  return out.str();
}

string engine::formatSummary(int datasets, int evaluated) {
  std::ostringstream out;
  out << "REPORT datasets=" << datasets << " evaluated=" << evaluated;
  return out.str();
}
