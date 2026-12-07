#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

i64 top_edge(const Match &match) {
  const EdgeSet values = edges(match);
  return max(values.home, max(values.draw, values.away));
}

i64 top_probability(const Match &match) {
  const Probabilities values = model_probabilities(match);
  return max(values.home, max(values.draw, values.away));
}

vector<Match> filter_records(const vector<Match> &matches,
                             const optional<string> &league,
                             const optional<string> &status,
                             const string &sort_mode, i64 limit) {
  vector<Match> selected;
  for (const Match &match : matches) {
    if (league.has_value() && match.league != league.value()) continue;
    if (status.has_value() && match.status != status.value()) continue;
    selected.push_back(match);
  }
  std::sort(selected.begin(), selected.end(), [&sort_mode](const Match &left, const Match &right) {
    if (sort_mode == "id") return left.id < right.id;
    const i64 left_score = sort_mode == "prob" ? top_probability(left) : top_edge(left);
    const i64 right_score = sort_mode == "prob" ? top_probability(right) : top_edge(right);
    if (left_score != right_score) return left_score > right_score;
    return left.id < right.id;
  });
  if (static_cast<i64>(selected.size()) > limit) selected.resize(static_cast<size_t>(limit));
  return selected;
}

vector<Match> leaderboard(const vector<Match> &matches,
                          const optional<string> &league, i64 k) {
  vector<Match> selected;
  for (const Match &match : matches) {
    if (league.has_value() && match.league != league.value()) continue;
    selected.push_back(match);
  }
  sort(selected.begin(), selected.end(), [](const Match &left, const Match &right) {
    const i64 left_edge = top_edge(left);
    const i64 right_edge = top_edge(right);
    if (left_edge != right_edge) return left_edge > right_edge;
    const i64 left_prob = top_probability(left);
    const i64 right_prob = top_probability(right);
    if (left_prob != right_prob) return left_prob > right_prob;
    return left.id < right.id;
  });
  if (static_cast<i64>(selected.size()) > k) selected.resize(static_cast<size_t>(k));
  return selected;
}
}  // namespace engine
