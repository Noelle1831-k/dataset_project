#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  return total / static_cast<i64>(values.size());
}

i64 engine::met_median(const vector<i64> &values) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[middle];
  }
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::met_percentile(const vector<i64> &values, i64 num, i64 den) {
  if (values.empty()) {
    return 0;
  }
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  i64 span = static_cast<i64>(ordered.size()) - 1;
  i64 index = (span * num) / den;
  return ordered[static_cast<size_t>(index)];
}

vector<string> engine::met_filter(const vector<Timer> &rows) {
  vector<string> lines;
  lines.push_back("FILTER count=" + to_string(rows.size()));
  for (const Timer &timer : rows) {
    lines.push_back("ROW id=" + timer.ident + " phase=" + timer.phase +
                    " state=" + timer.status + " turns=" +
                    to_string(timer.turns) + " remaining=" +
                    to_string(dom_remaining(timer)) + " alert=" +
                    (timer.flagged ? "yes" : "no"));
  }
  return lines;
}

vector<string> engine::met_rank(const vector<Timer> &rows) {
  vector<string> lines;
  lines.push_back("RANK count=" + to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); index += 1) {
    const Timer &timer = rows[index];
    lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + timer.ident +
                    " remaining=" + to_string(dom_remaining(timer)) +
                    " phase=" + timer.phase);
  }
  return lines;
}

vector<string> engine::met_stats(const vector<Timer> &items, i64 ticks,
                                 i64 rollbacks) {
  vector<i64> values;
  i64 active = 0;
  i64 paused = 0;
  i64 finished = 0;
  i64 alerts = 0;
  i64 total_turns = 0;
  for (const Timer &timer : items) {
    values.push_back(timer.used);
    alerts += timer.alerts;
    total_turns += timer.total_turns;
    if (timer.status == kActive) {
      active += 1;
    } else if (timer.status == kPaused) {
      paused += 1;
    } else if (timer.status == kFinished) {
      finished += 1;
    }
  }
  vector<string> lines;
  lines.push_back("STATS count=" + to_string(items.size()) + " active=" +
                  to_string(active) + " paused=" + to_string(paused) +
                  " finished=" + to_string(finished) + " alerts=" +
                  to_string(alerts) + " mean=" + to_string(met_mean(values)) +
                  " median=" + to_string(met_median(values)) + " p90=" +
                  to_string(met_percentile(values, 9, 10)) + " total_turns=" +
                  to_string(total_turns) + " ticks=" + to_string(ticks) +
                  " rollbacks=" + to_string(rollbacks));
  return lines;
}
