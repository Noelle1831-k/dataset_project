#include "app.h"

static int dp_value[1801];
static unsigned char dp_choice[MAX_EXERCISES][1801];

typedef struct {
  int score;
  char aid[ID_CAP];
} RankRow;

static int compare_rank(const void *left, const void *right) {
  const RankRow *a = (const RankRow *)left;
  const RankRow *b = (const RankRow *)right;
  if (a->score != b->score) {
    return b->score - a->score;
  }
  return strcmp(a->aid, b->aid);
}

Plan select_plan(Store *state, const Athlete *athlete, int budget) {
  Plan plan;
  Exercise *items[MAX_EXERCISES];
  int item_count;
  int index;
  int cap;
  char swap[ID_CAP];
  plan.count = 0;
  plan.secs = 0;
  plan.value = 0;
  item_count = exercises_of(state, athlete->sport, items, MAX_EXERCISES);
  if (item_count == 0) {
    return plan;
  }
  for (cap = 0; cap <= budget; cap += 1) {
    dp_value[cap] = 0;
  }
  for (index = 0; index < item_count; index += 1) {
    memset(dp_choice[index], 0, (size_t)(budget + 1));
    int weight = items[index]->secs;
    int value = items[index]->load * 100 + items[index]->secs / 10;
    for (cap = budget; cap >= weight; cap -= 1) {
      int candidate = dp_value[cap - weight] + value;
      if (candidate > dp_value[cap]) {
        dp_value[cap] = candidate;
        dp_choice[index][cap] = 1;
      }
    }
  }
  cap = budget;
  for (index = item_count - 1; index >= 0; index -= 1) {
    if (dp_choice[index][cap] == 0) {
      continue;
    }
    snprintf(plan.ids[plan.count], ID_CAP, "%s", items[index]->eid);
    plan.count += 1;
    plan.secs += items[index]->secs;
    cap -= items[index]->secs;
  }
  for (index = 0; index < plan.count / 2; index += 1) {
    snprintf(swap, ID_CAP, "%s", plan.ids[index]);
    snprintf(plan.ids[index], ID_CAP, "%s", plan.ids[plan.count - 1 - index]);
    snprintf(plan.ids[plan.count - 1 - index], ID_CAP, "%s", swap);
  }
  plan.value = dp_value[budget];
  return plan;
}

void cmd_rank(Store *state, char *tokens[], int n) {
  Athlete *people[MAX_ATHLETES];
  Injury *records[MAX_INJURIES];
  RankRow rows[MAX_ATHLETES];
  int limit = 0;
  int count;
  int index;
  int shown;
  if (n != 3) {
    printf("ERR ARG\n");
    return;
  }
  if (!is_name(tokens[1]) || !parse_int(tokens[2], 1, 100, &limit)) {
    printf("ERR ARG\n");
    return;
  }
  count = athletes_of(state, tokens[1], people, MAX_ATHLETES);
  for (index = 0; index < count; index += 1) {
    int injury_count = injuries_of(state, people[index]->aid, records, MAX_INJURIES);
    rows[index].score = score_of(people[index], records, injury_count);
    snprintf(rows[index].aid, ID_CAP, "%s", people[index]->aid);
  }
  qsort(rows, (size_t)count, sizeof(RankRow), compare_rank);
  shown = count < limit ? count : limit;
  printf("RANK %s %d ", tokens[1], shown);
  if (shown == 0) {
    printf("-");
  } else {
    for (index = 0; index < shown; index += 1) {
      if (index > 0) {
        printf(",");
      }
      printf("%s:%d", rows[index].aid, rows[index].score);
    }
  }
  printf("\n");
}
