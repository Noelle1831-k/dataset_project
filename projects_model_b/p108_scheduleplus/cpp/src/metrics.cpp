#include "common.hpp"

using namespace std;
using namespace engine;

int engine::met_mean(const vector<int> &values) {
  if (values.empty()) {
    return 0;
  }
  i64 total = 0;
  for (const int value : values) {
    total += value;
  }
  return static_cast<int>(total / static_cast<i64>(values.size()));
}

int engine::met_median(const vector<int> &values) {
  if (values.empty()) {
    return 0;
  }
  vector<int> ordered = values;
  sort(ordered.begin(), ordered.end());
  const size_t middle = ordered.size() / 2;
  if (ordered.size() % 2 == 1) {
    return ordered[middle];
  }
  return (ordered[middle - 1] + ordered[middle]) / 2;
}

int engine::met_percentile90(const vector<int> &values) {
  if (values.empty()) {
    return 0;
  }
  vector<int> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t index = (ordered.size() * 90) / 100;
  if (index >= ordered.size()) {
    index = ordered.size() - 1;
  }
  return ordered[index];
}

namespace {

int count_flow(const vector<Task> &tasks, Flow wanted) {
  int total = 0;
  for (const Task &task : tasks) {
    if (task.flow_state() == wanted) {
      total += 1;
    }
  }
  return total;
}

}  // namespace

vector<string> engine::met_report(const Registry &registry) {
  const vector<Task> tasks = registry.all();
  int planned = 0;
  int span = 0;
  registry.totals(planned, span);
  vector<int> pri;
  vector<int> dur;
  for (const Task &task : tasks) {
    pri.push_back(task.pri);
    dur.push_back(task.dur);
  }
  const int dur_mean = met_mean(dur);
  int outliers = 0;
  for (const int value : dur) {
    if (value > dur_mean * 2) {
      outliers += 1;
    }
  }
  const i64 rate = span == 0 ? 0 : (static_cast<i64>(planned) * 10000) / span;
  vector<string> lines;
  lines.push_back("REPORT count=" + to_string(tasks.size()) + " done=" +
                  to_string(count_flow(tasks, Flow::Done)) + " active=" +
                  to_string(count_flow(tasks, Flow::Active)) + " pending=" +
                  to_string(count_flow(tasks, Flow::Pending)));
  lines.push_back("PRI mean=" + to_string(met_mean(pri)) + " median=" +
                  to_string(met_median(pri)) + " p90=" + to_string(met_percentile90(pri)));
  lines.push_back("DUR mean=" + to_string(dur_mean) + " median=" +
                  to_string(met_median(dur)) + " p90=" + to_string(met_percentile90(dur)) +
                  " outliers=" + to_string(outliers));
  lines.push_back("UTIL planned=" + to_string(planned) + " span=" + to_string(span) +
                  " rate=" + to_string(rate));
  return lines;
}
