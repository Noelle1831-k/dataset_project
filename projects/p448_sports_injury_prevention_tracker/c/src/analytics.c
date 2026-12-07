#include "app.h"

Summary summarize(Injury **records, int count) {
  Summary result;
  int severity_sum = 0;
  int days_sum = 0;
  int recovery_sum = 0;
  int index;
  result.count = count;
  for (index = 0; index < count; index += 1) {
    severity_sum += records[index]->severity;
    days_sum += records[index]->days;
    recovery_sum += records[index]->recovery;
  }
  result.days = days_sum;
  if (count == 0) {
    result.avg_sev = 0;
    result.avg_rec = 100;
    return result;
  }
  result.avg_sev = severity_sum / count;
  result.avg_rec = recovery_sum / count;
  return result;
}

int score_of(const Athlete *athlete, Injury **records, int count) {
  Summary summary = summarize(records, count);
  int severity_sum = 0;
  int raw;
  int index;
  for (index = 0; index < count; index += 1) {
    severity_sum += records[index]->severity;
  }
  raw = athlete->level * 100 + summary.avg_rec * 2 + athlete->plan_value / 10;
  raw -= severity_sum * 25 + summary.days / 2;
  if (raw > 0) {
    return raw;
  }
  return 0;
}

void cmd_stats(Store *state) {
  Injury *records[MAX_INJURIES];
  Summary summary;
  int index;
  int avg_rec;
  for (index = 0; index < state->injury_count; index += 1) {
    records[index] = &state->injuries[index];
  }
  summary = summarize(records, state->injury_count);
  avg_rec = summary.avg_rec;
  if (summary.count == 0) {
    avg_rec = 0;
  }
  printf("STATS %d %d %d %d %d %d\n", state->athlete_count, state->exercise_count,
         summary.count, summary.avg_sev, avg_rec, summary.days);
}
