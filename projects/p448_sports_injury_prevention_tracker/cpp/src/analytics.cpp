#include "app.hpp"

using namespace std;

Summary summarize(const vector<Injury *> &records) {
  Summary result;
  result.count = static_cast<int>(records.size());
  int severity_sum = 0;
  int days_sum = 0;
  int recovery_sum = 0;
  for (size_t index = 0; index < records.size(); index += 1) {
    severity_sum += records[index]->severity;
    days_sum += records[index]->days;
    recovery_sum += records[index]->recovery;
  }
  result.days = days_sum;
  if (result.count == 0) {
    result.avg_sev = 0;
    result.avg_rec = 100;
    return result;
  }
  result.avg_sev = severity_sum / result.count;
  result.avg_rec = recovery_sum / result.count;
  return result;
}

int score_of(const Athlete &athlete, const vector<Injury *> &records) {
  Summary summary = summarize(records);
  int severity_sum = 0;
  for (size_t index = 0; index < records.size(); index += 1) {
    severity_sum += records[index]->severity;
  }
  int raw = athlete.level * 100 + summary.avg_rec * 2 + athlete.plan_value / 10;
  raw -= severity_sum * 25 + summary.days / 2;
  if (raw > 0) {
    return raw;
  }
  return 0;
}

string stats_line(Store &state) {
  vector<Injury *> records;
  for (map<string, Injury>::iterator it = state.injuries.begin(); it != state.injuries.end(); ++it) {
    records.push_back(&it->second);
  }
  Summary summary = summarize(records);
  int avg_rec = summary.avg_rec;
  if (summary.count == 0) {
    avg_rec = 0;
  }
  return "STATS " + to_string(state.athlete_count()) + " " + to_string(state.exercise_count()) +
         " " + to_string(summary.count) + " " + to_string(summary.avg_sev) + " " +
         to_string(avg_rec) + " " + to_string(summary.days);
}
