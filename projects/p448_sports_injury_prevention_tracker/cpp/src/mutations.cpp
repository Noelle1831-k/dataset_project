#include "app.hpp"

using namespace std;

static HistoryEntry make_entry(const string &kind, const string &id) {
  HistoryEntry entry;
  entry.kind = kind;
  entry.id = id;
  entry.prev1 = 0;
  entry.prev2 = 0;
  return entry;
}

string create_athlete(Store &state, History &hist, const vector<string> &tokens) {
  if (tokens.size() != 6) {
    return "ERR ARG";
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    return "ERR ARG";
  }
  int age = 0;
  int level = 0;
  if (!parse_int(tokens[4], 10, 90, age) || !parse_int(tokens[5], 1, 5, level)) {
    return "ERR ARG";
  }
  if (get_athlete(state, tokens[1]) != NULL) {
    return "ERR DUP";
  }
  Athlete athlete;
  athlete.aid = tokens[1];
  athlete.name = tokens[2];
  athlete.sport = tokens[3];
  athlete.age = age;
  athlete.level = level;
  athlete.plan_secs = 0;
  athlete.plan_value = 0;
  state.athletes[athlete.aid] = athlete;
  hist.push(make_entry("ATHLETE", athlete.aid));
  return "OK ATHLETE " + athlete.aid;
}

string create_exercise(Store &state, History &hist, const vector<string> &tokens) {
  if (tokens.size() != 6) {
    return "ERR ARG";
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    return "ERR ARG";
  }
  int secs = 0;
  int load = 0;
  if (!parse_int(tokens[4], 30, 600, secs) || !parse_int(tokens[5], 1, 10, load)) {
    return "ERR ARG";
  }
  if (get_exercise(state, tokens[1]) != NULL) {
    return "ERR DUP";
  }
  if (state.exercise_count() >= MAX_EXERCISES) {
    return "ERR LIMIT";
  }
  Exercise exercise;
  exercise.eid = tokens[1];
  exercise.name = tokens[2];
  exercise.sport = tokens[3];
  exercise.secs = secs;
  exercise.load = load;
  state.exercises[exercise.eid] = exercise;
  hist.push(make_entry("EXERCISE", exercise.eid));
  return "OK EXERCISE " + exercise.eid;
}

string log_injury(Store &state, History &hist, const vector<string> &tokens) {
  if (tokens.size() != 6) {
    return "ERR ARG";
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    return "ERR ARG";
  }
  int severity = 0;
  int days = 0;
  if (!parse_int(tokens[4], 1, 10, severity) || !parse_int(tokens[5], 0, 3650, days)) {
    return "ERR ARG";
  }
  if (get_injury(state, tokens[1]) != NULL) {
    return "ERR DUP";
  }
  if (get_athlete(state, tokens[2]) == NULL) {
    return "ERR NOENT";
  }
  Injury injury;
  injury.iid = tokens[1];
  injury.aid = tokens[2];
  injury.kind = tokens[3];
  injury.severity = severity;
  injury.days = days;
  injury.recovery = 0;
  state.injuries[injury.iid] = injury;
  hist.push(make_entry("INJURY", injury.iid));
  return "OK INJURY " + injury.iid;
}

string update_progress(Store &state, History &hist, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return "ERR ARG";
  }
  int delta = 0;
  if (!is_name(tokens[1]) || !parse_int(tokens[2], -100, 100, delta)) {
    return "ERR ARG";
  }
  Injury *record = get_injury(state, tokens[1]);
  if (record == NULL) {
    return "ERR NOENT";
  }
  int updated = record->recovery + delta;
  if (updated < 0 || updated > 100) {
    return "ERR RANGE";
  }
  HistoryEntry entry = make_entry("PROGRESS", tokens[1]);
  entry.prev1 = record->recovery;
  hist.push(entry);
  record->recovery = updated;
  return "OK PROGRESS " + tokens[1] + " " + to_string(updated);
}

string plan_routine(Store &state, History &hist, const vector<string> &tokens) {
  if (tokens.size() != 3) {
    return "ERR ARG";
  }
  int budget = 0;
  if (!is_name(tokens[1]) || !parse_int(tokens[2], 60, 1800, budget)) {
    return "ERR ARG";
  }
  Athlete *athlete = get_athlete(state, tokens[1]);
  if (athlete == NULL) {
    return "ERR NOENT";
  }
  HistoryEntry entry = make_entry("ROUTINE", tokens[1]);
  entry.prev1 = athlete->plan_secs;
  entry.prev2 = athlete->plan_value;
  hist.push(entry);
  Plan plan = select_plan(state, *athlete, budget);
  athlete->plan_secs = plan.secs;
  athlete->plan_value = plan.value;
  return "ROUTINE " + tokens[1] + " " + to_string(plan.ids.size()) + " " +
         to_string(plan.secs) + " " + to_string(plan.value) + " " + join_ids(plan.ids);
}
