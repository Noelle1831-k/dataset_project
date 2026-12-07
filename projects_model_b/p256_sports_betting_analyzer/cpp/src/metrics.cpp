#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

static i64 floor_div(i64 numerator, i64 denominator) {
  if (numerator >= 0) return numerator / denominator;
  return -((-numerator + denominator - 1) / denominator);
}

i64 average(const vector<i64> &values) {
  if (values.empty()) return 0;
  i64 total = 0;
  for (i64 value : values) total += value;
  return floor_div(total, static_cast<i64>(values.size()));
}

i64 median(const vector<i64> &values) {
  if (values.empty()) return 0;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  const size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) return ordered[middle];
  return floor_div(ordered[middle - 1] + ordered[middle], 2);
}

i64 percentile(const vector<i64> &values, i64 percent) {
  if (values.empty()) return 0;
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  const i64 index = (static_cast<i64>(ordered.size()) - 1) * percent / 100;
  return ordered[static_cast<size_t>(index)];
}

i64 outlier_count(const vector<i64> &values) {
  if (values.size() < 3) return 0;
  const i64 mean = average(values);
  i64 count = 0;
  for (i64 value : values) {
    if (std::llabs(value - mean) > 250) ++count;
  }
  return count;
}

Summary summarize(const vector<Match> &matches) {
  vector<i64> home_probs;
  vector<i64> edge_values;
  map<string, i64> counts;
  for (const Match &match : matches) {
    home_probs.push_back(model_probabilities(match).home);
    edge_values.push_back(top_edge(match));
    counts[match.status] += 1;
  }
  Summary summary;
  summary.matches = static_cast<i64>(matches.size());
  summary.open = counts["OPEN"];
  summary.voided = counts["VOID"];
  summary.settled = counts["SETTLED"];
  summary.avg_home = average(home_probs);
  summary.median_edge = median(edge_values);
  summary.p90_edge = percentile(edge_values, 90);
  summary.outliers = outlier_count(edge_values);
  if (!matches.empty()) {
    vector<Match> ordered = matches;
    sort(ordered.begin(), ordered.end(), [](const Match &left, const Match &right) {
      const i64 gap = top_edge(right) - top_edge(left);
      if (gap != 0) return gap < 0;
      return left.id < right.id;
    });
    summary.top = ordered.front().id;
  }
  return summary;
}

string render_report(const Summary &summary) {
  return "OK REPORT matches=" + to_string(summary.matches) +
         " open=" + to_string(summary.open) + " void=" + to_string(summary.voided) +
         " settled=" + to_string(summary.settled) + " avg_home=" + to_string(summary.avg_home) +
         " median_edge=" + to_string(summary.median_edge) +
         " p90_edge=" + to_string(summary.p90_edge) +
         " outliers=" + to_string(summary.outliers) + " top=" + summary.top;
}

string render_filter_row(const Match &match, i64 probability, i64 edge) {
  return "ROW id=" + match.id + " league=" + match.league + " status=" + match.status +
         " prob=" + to_string(probability) + " edge=" + to_string(edge);
}
}  // namespace engine
