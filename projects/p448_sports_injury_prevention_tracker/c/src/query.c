#include "app.h"

void cmd_status(Store *state, char *tokens[], int n) {
  Athlete *athlete;
  Injury *records[MAX_INJURIES];
  Summary summary;
  int injury_count;
  int score;
  if (n != 2) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1])) {
    printf("ERR ARG\n");
    return;
  }
  athlete = get_athlete(state, tokens[1]);
  if (athlete == NULL) {
    printf("ERR NOENT\n");
    return;
  }
  injury_count = injuries_of(state, athlete->aid, records, MAX_INJURIES);
  summary = summarize(records, injury_count);
  score = score_of(athlete, records, injury_count);
  printf("STATUS %s %s %s %d %d %d %d %d %d %d\n", athlete->aid, athlete->name, athlete->sport,
         athlete->age, athlete->level, summary.count, summary.avg_sev, summary.days,
         summary.avg_rec, score);
}

void cmd_list(Store *state, char *tokens[], int n) {
  Athlete *people[MAX_ATHLETES];
  int count;
  int min_level = 0;
  int matched = 0;
  int printed = 0;
  int index;
  if (n < 2 || n > 3) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1])) {
    printf("ERR ARG\n");
    return;
  }
  if (n == 3 && !parse_int(tokens[2], 1, 5, &min_level)) {
    printf("ERR ARG\n");
    return;
  }
  count = athletes_of(state, tokens[1], people, MAX_ATHLETES);
  for (index = 0; index < count; index += 1) {
    if (min_level > 0 && people[index]->level < min_level) {
      continue;
    }
    matched += 1;
  }
  printf("LIST %s %d ", tokens[1], matched);
  for (index = 0; index < count; index += 1) {
    if (min_level > 0 && people[index]->level < min_level) {
      continue;
    }
    if (printed > 0) {
      printf(",");
    }
    printf("%s", people[index]->aid);
    printed += 1;
  }
  if (printed == 0) {
    printf("-");
  }
  printf("\n");
}
