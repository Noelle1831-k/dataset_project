#include "common.hpp"
using namespace std;
using namespace engine;
bool engine::compute_summary(const vector<Record>& records, Summary& out) {
  if (records.empty()) return false;
  vector<i64> values;
  for (const Record& record : records) values.push_back(record.severity);
  sort(values.begin(), values.end());
  out.count = static_cast<i64>(values.size());
  i64 total = 0;
  for (i64 value : values) total += value;
  const size_t middle = values.size() / 2;
  out.median = values.size() % 2 == 1 ? values[middle] : (values[middle - 1] + values[middle]) / 2;
  out.mean_bp = total * 10000 / out.count;
  out.maxv = values.back();
  out.minv = values.front();
  out.spread = out.maxv - out.minv;
  return true;
}
string engine::format_report(const string& symptom, const vector<Record>& records) {
  Summary summary;
  if (!compute_summary(records, summary)) return "ERR EMPTY";
  return "OK REPORT symptom=" + symptom + " count=" + to_string(summary.count) +
    " mean_bp=" + to_string(summary.mean_bp) + " median=" + to_string(summary.median) +
    " max=" + to_string(summary.maxv) + " min=" + to_string(summary.minv) +
    " spread=" + to_string(summary.spread);
}
