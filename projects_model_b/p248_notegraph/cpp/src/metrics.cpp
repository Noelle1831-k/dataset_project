#include "common.hpp"

using namespace std;
using namespace engine;

struct Ranked {
  string id;
  i64 score;
  int incoming;
  int outgoing;
};

static int lower_median(const vector<int> &weights) {
  if (weights.empty()) {
    return 0;
  }
  return weights[(weights.size() - 1) / 2];
}

static int nearest_p90(const vector<int> &weights) {
  if (weights.empty()) {
    return 0;
  }
  size_t count = weights.size();
  i64 index = static_cast<i64>((9 * count + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  return weights[static_cast<size_t>(index)];
}

vector<string> engine::render_report(const Registry &registry, const Args &args) {
  require_args(args, {"limit"});
  int limit = read_int(args, "limit", 3, 1, 10);
  vector<int> weights;
  vector<Ranked> ranked;
  i64 total = 0;
  for (const auto &entry : registry.nodes) {
    const Node &node = entry.second;
    weights.push_back(node.weight);
    total += node.weight;
    Influence value = registry.influence(node);
    ranked.push_back({node.id, value.score, value.incoming, value.outgoing});
  }
  sort(weights.begin(), weights.end());
  int outliers = 0;
  for (int weight : weights) {
    if (weight > 80) {
      outliers += 1;
    }
  }
  i64 mean = weights.empty() ? 0 : total / static_cast<i64>(weights.size());
  string stats = "STATS nodes=" + to_string(registry.node_count()) +
                 " edges=" + to_string(registry.edge_count()) +
                 " weight_sum=" + to_string(total) +
                 " weight_mean=" + to_string(mean) +
                 " weight_median=" + to_string(lower_median(weights)) +
                 " weight_p90=" + to_string(nearest_p90(weights)) +
                 " outliers=" + to_string(outliers);
  sort(ranked.begin(), ranked.end(), [](const Ranked &left, const Ranked &right) {
    if (left.score != right.score) {
      return left.score > right.score;
    }
    return left.id < right.id;
  });
  vector<string> lines;
  lines.push_back(stats);
  int shown = min(static_cast<int>(ranked.size()), limit);
  for (int index = 0; index < shown; ++index) {
    const Ranked &item = ranked[static_cast<size_t>(index)];
    lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + item.id +
                    " score=" + to_string(item.score) +
                    " in=" + to_string(item.incoming) +
                    " out=" + to_string(item.outgoing));
  }
  return lines;
}
