#include "app.h"

static void record(History *hist, const char *kind, const char *id, int prev1, int prev2) {
  HistoryEntry entry;
  snprintf(entry.kind, sizeof(entry.kind), "%s", kind);
  snprintf(entry.id, sizeof(entry.id), "%s", id);
  entry.prev1 = prev1;
  entry.prev2 = prev2;
  history_push(hist, &entry);
}

void cmd_athlete(Store *state, History *hist, char *tokens[], int n) {
  Athlete athlete;
  int age = 0;
  int level = 0;
  if (n != 6) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(tokens[4], 10, 90, &age) || !parse_int(tokens[5], 1, 5, &level)) {
    printf("ERR ARG\n");
    return;
  }
  if (get_athlete(state, tokens[1]) != NULL) {
    printf("ERR DUP\n");
    return;
  }
  snprintf(athlete.aid, sizeof(athlete.aid), "%s", tokens[1]);
  snprintf(athlete.name, sizeof(athlete.name), "%s", tokens[2]);
  snprintf(athlete.sport, sizeof(athlete.sport), "%s", tokens[3]);
  athlete.age = age;
  athlete.level = level;
  athlete.plan_secs = 0;
  athlete.plan_value = 0;
  add_athlete(state, &athlete);
  record(hist, "ATHLETE", athlete.aid, 0, 0);
  printf("OK ATHLETE %s\n", athlete.aid);
}

void cmd_exercise(Store *state, History *hist, char *tokens[], int n) {
  Exercise exercise;
  int secs = 0;
  int load = 0;
  if (n != 6) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(tokens[4], 30, 600, &secs) || !parse_int(tokens[5], 1, 10, &load)) {
    printf("ERR ARG\n");
    return;
  }
  if (get_exercise(state, tokens[1]) != NULL) {
    printf("ERR DUP\n");
    return;
  }
  if (state->exercise_count >= MAX_EXERCISES) {
    printf("ERR LIMIT\n");
    return;
  }
  snprintf(exercise.eid, sizeof(exercise.eid), "%s", tokens[1]);
  snprintf(exercise.name, sizeof(exercise.name), "%s", tokens[2]);
  snprintf(exercise.sport, sizeof(exercise.sport), "%s", tokens[3]);
  exercise.secs = secs;
  exercise.load = load;
  add_exercise(state, &exercise);
  record(hist, "EXERCISE", exercise.eid, 0, 0);
  printf("OK EXERCISE %s\n", exercise.eid);
}

void cmd_injury(Store *state, History *hist, char *tokens[], int n) {
  Injury injury;
  int severity = 0;
  int days = 0;
  if (n != 6) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !is_name(tokens[2]) || !is_name(tokens[3])) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(tokens[4], 1, 10, &severity) || !parse_int(tokens[5], 0, 3650, &days)) {
    printf("ERR ARG\n");
    return;
  }
  if (get_injury(state, tokens[1]) != NULL) {
    printf("ERR DUP\n");
    return;
  }
  if (get_athlete(state, tokens[2]) == NULL) {
    printf("ERR NOENT\n");
    return;
  }
  snprintf(injury.iid, sizeof(injury.iid), "%s", tokens[1]);
  snprintf(injury.aid, sizeof(injury.aid), "%s", tokens[2]);
  snprintf(injury.kind, sizeof(injury.kind), "%s", tokens[3]);
  injury.severity = severity;
  injury.days = days;
  injury.recovery = 0;
  add_injury(state, &injury);
  record(hist, "INJURY", injury.iid, 0, 0);
  printf("OK INJURY %s\n", injury.iid);
}

void cmd_progress(Store *state, History *hist, char *tokens[], int n) {
  Injury *found;
  int delta = 0;
  int updated;
  if (n != 3) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !parse_int(tokens[2], -100, 100, &delta)) {
    printf("ERR ARG\n");
    return;
  }
  found = get_injury(state, tokens[1]);
  if (found == NULL) {
    printf("ERR NOENT\n");
    return;
  }
  updated = found->recovery + delta;
  if (updated < 0 || updated > 100) {
    printf("ERR RANGE\n");
    return;
  }
  record(hist, "PROGRESS", tokens[1], found->recovery, 0);
  found->recovery = updated;
  printf("OK PROGRESS %s %d\n", tokens[1], updated);
}

void cmd_routine(Store *state, History *hist, char *tokens[], int n) {
  Athlete *athlete;
  Plan plan;
  int budget = 0;
  int index;
  if (n != 3) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !parse_int(tokens[2], 60, 1800, &budget)) {
    printf("ERR ARG\n");
    return;
  }
  athlete = get_athlete(state, tokens[1]);
  if (athlete == NULL) {
    printf("ERR NOENT\n");
    return;
  }
  record(hist, "ROUTINE", tokens[1], athlete->plan_secs, athlete->plan_value);
  plan = select_plan(state, athlete, budget);
  athlete->plan_secs = plan.secs;
  athlete->plan_value = plan.value;
  printf("ROUTINE %s %d %d %d ", tokens[1], plan.count, plan.secs, plan.value);
  if (plan.count == 0) {
    printf("-");
  } else {
    for (index = 0; index < plan.count; index += 1) {
      if (index > 0) {
        printf(",");
      }
      printf("%s", plan.ids[index]);
    }
  }
  printf("\n");
}
