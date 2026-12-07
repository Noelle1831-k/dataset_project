#include "common.hpp"

using namespace std;

namespace engine {

ReportStats::ReportStats()
    : count(0),
      dist_total(0),
      mins_total(0),
      budget_total(0),
      burned(0),
      score_mean(0),
      score_median(0),
      score_p90(0),
      score_min(0),
      score_max(0) {}

i64 met_mean(const vector<i64> &scores) {
  if (scores.empty()) {
    return 0;
  }
  i64 total = 0;
  for (size_t i = 0; i < scores.size(); ++i) {
    total += scores[i];
  }
  return total / static_cast<i64>(scores.size());
}

i64 met_median(const vector<i64> &scores) {
  if (scores.empty()) {
    return 0;
  }
  vector<i64> ordered = scores;
  sort(ordered.begin(), ordered.end());
  const size_t mid = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[mid];
  }
  return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 met_percentile(const vector<i64> &scores, i64 pct) {
  if (scores.empty()) {
    return 0;
  }
  vector<i64> ordered = scores;
  sort(ordered.begin(), ordered.end());
  i64 index = (static_cast<i64>(ordered.size()) - 1) * pct / 100;
  if (index < 0) {
    index = 0;
  }
  if (index >= static_cast<i64>(ordered.size())) {
    index = static_cast<i64>(ordered.size()) - 1;
  }
  return ordered[static_cast<size_t>(index)];
}

ReportStats met_compute(const Registry &reg) {
  ReportStats stats;
  const vector<Trip> trips = reg.ordered(false);
  vector<i64> scores;
  scores.reserve(trips.size());
  for (size_t i = 0; i < trips.size(); ++i) {
    scores.push_back(trips[i].score);
  }
  stats.count = static_cast<i64>(trips.size());
  stats.dist_total = reg.dist_total;
  stats.mins_total = reg.mins_total;
  stats.budget_total = reg.budget_total;
  stats.burned = reg.closed_budget();
  stats.score_mean = met_mean(scores);
  stats.score_median = met_median(scores);
  stats.score_p90 = met_percentile(scores, 90);
  if (!scores.empty()) {
    stats.score_min = scores[0];
    stats.score_max = scores[0];
    for (size_t i = 1; i < scores.size(); ++i) {
      stats.score_min = min(stats.score_min, scores[i]);
      stats.score_max = max(stats.score_max, scores[i]);
    }
  }
  return stats;
}

string met_render_report(const ReportStats &stats) {
  string line = "REPORT";
  line += " count=" + to_string(stats.count);
  line += " dist_total=" + to_string(stats.dist_total);
  line += " mins_total=" + to_string(stats.mins_total);
  line += " budget_total=" + to_string(stats.budget_total);
  line += " burned=" + to_string(stats.burned);
  line += " score_mean=" + to_string(stats.score_mean);
  line += " score_median=" + to_string(stats.score_median);
  line += " score_p90=" + to_string(stats.score_p90);
  line += " score_min=" + to_string(stats.score_min);
  line += " score_max=" + to_string(stats.score_max);
  return line;
}

string met_render_trip(const Trip &trip) {
  string line = "TRIP id=" + to_string(trip.id);
  line += " name=" + trip.name;
  line += " route=" + trip.route;
  line += " dist=" + to_string(trip.dist);
  line += " mins=" + to_string(trip.mins);
  line += " budget=" + to_string(trip.budget);
  line += " status=" + trip.status;
  line += " score=" + to_string(trip.score);
  return line;
}

string met_render_rank(i64 rank, const Trip &trip) {
  const i64 score = trip.score > kMaxBps ? kMaxBps : trip.score;
  string line = "RANK rank=" + to_string(rank);
  line += " id=" + to_string(trip.id);
  line += " name=" + trip.name;
  line += " score=" + to_string(score);
  return line;
}

string met_render_inspect(const Trip &trip, size_t depth) {
  return met_render_trip(trip) + " depth=" + to_string(static_cast<i64>(depth));
}

vector<i64> met_outliers(const Registry &reg, i64 low, i64 high) {
  vector<i64> found;
  for (unordered_map<i64, Trip>::const_iterator it = reg.items.begin(); it != reg.items.end();
       ++it) {
    if (it->second.score < low || it->second.score > high) {
      found.push_back(it->first);
    }
  }
  sort(found.begin(), found.end());
  return found;
}

}  // namespace engine
