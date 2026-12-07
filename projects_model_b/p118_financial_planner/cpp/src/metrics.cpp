#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median_of(vector<i64> values) {
  i64 count = static_cast<i64>(values.size());
  if (count == 0) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  if (count % 2 == 1) {
    return values[static_cast<size_t>(count / 2)];
  }
  i64 left = values[static_cast<size_t>(count / 2 - 1)];
  i64 right = values[static_cast<size_t>(count / 2)];
  return (left + right) / 2;
}

i64 engine::percentile90_of(vector<i64> values) {
  i64 count = static_cast<i64>(values.size());
  if (count == 0) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  i64 index = (count - 1) * 90 / 100;
  return values[static_cast<size_t>(index)];
}

Summary engine::summarize(const vector<Entry> &entries, const string &label) {
  Summary summary;
  summary.label = label;
  summary.count = static_cast<i64>(entries.size());
  vector<i64> expenses;
  for (const Entry &entry : entries) {
    if (entry.kind == "income") {
      summary.income += entry.amt;
    } else {
      summary.expense += entry.amt;
      expenses.push_back(entry.amt);
    }
  }
  summary.net = summary.income - summary.expense;
  summary.avg = expenses.empty()
                    ? 0
                    : summary.expense / static_cast<i64>(expenses.size());
  summary.savings_bp = signed_bp(summary.net, summary.income);
  summary.median = median_of(expenses);
  summary.p90 = percentile90_of(expenses);
  return summary;
}

string engine::format_report(const Summary &summary) {
  return "REPORT period=" + summary.label + " entries=" + to_string(summary.count) +
         " income=" + to_string(summary.income) + " expense=" + to_string(summary.expense) +
         " net=" + to_string(summary.net) + " savings_bp=" + to_string(summary.savings_bp) +
         " avg_expense=" + to_string(summary.avg) + " median_expense=" +
         to_string(summary.median) + " p90_expense=" + to_string(summary.p90);
}

vector<string> engine::format_leaderboard(const string &metric, const vector<Row> &rows,
                                          const string &unit) {
  vector<string> lines;
  lines.push_back("LEADERBOARD metric=" + metric + " count=" + to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); ++index) {
    lines.push_back(to_string(index + 1) + ". " + rows[index].key + " " +
                    to_string(rows[index].value) + " " + unit);
  }
  return lines;
}
