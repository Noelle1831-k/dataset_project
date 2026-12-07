#include "common.hpp"
using namespace std;
using namespace engine;
vector<string> engine::filter_records(const vector<Record>& records, const string& symptom, i64 low, i64 high) {
  vector<Record> matches;
  for (const Record& record : records) {
    if (record.symptom == symptom && record.severity >= low && record.severity <= high) matches.push_back(record);
  }
  sort(matches.begin(), matches.end(), [](const Record& a, const Record& b) {
    if (a.severity != b.severity) return a.severity > b.severity;
    if (a.day != b.day) return a.day < b.day;
    return a.rid < b.rid;
  });
  vector<string> lines = {"OK FILTER count=" + to_string(static_cast<i64>(matches.size()))};
  for (const Record& record : matches) {
    lines.push_back("ITEM id=" + record.rid + " symptom=" + record.symptom +
      " severity=" + to_string(record.severity) + " day=" + to_string(record.day));
  }
  return lines;
}
vector<string> engine::leaderboard(const vector<Record>& records, i64 top_k) {
  struct Row { string symptom; i64 mean_bp; i64 count; };
  map<string, vector<i64>> groups;
  for (const Record& record : records) groups[record.symptom].push_back(record.severity);
  vector<Row> rows;
  for (const auto& pair : groups) {
    i64 total = 0;
    for (i64 value : pair.second) total += value;
    rows.push_back({pair.first, total * 10000 / static_cast<i64>(pair.second.size()), static_cast<i64>(pair.second.size())});
  }
  sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
    if (a.mean_bp != b.mean_bp) return a.mean_bp > b.mean_bp;
    if (a.count != b.count) return a.count > b.count;
    return a.symptom < b.symptom;
  });
  if (static_cast<i64>(rows.size()) > top_k) rows.resize(static_cast<size_t>(top_k));
  vector<string> lines = {"OK LEADERBOARD count=" + to_string(static_cast<i64>(rows.size()))};
  for (size_t i = 0; i < rows.size(); ++i) {
    lines.push_back("RANK rank=" + to_string(static_cast<i64>(i + 1)) + " symptom=" + rows[i].symptom +
      " mean_bp=" + to_string(rows[i].mean_bp) + " count=" + to_string(rows[i].count));
  }
  return lines;
}
