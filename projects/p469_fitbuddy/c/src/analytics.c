#include "app.h"

static const char *MUSCLE_NAMES[6] = {"chest", "back", "legs", "shoulders", "arms", "core"};

static int cmpText(const void *left, const void *right) {
  return strcmp((const char *)left, (const char *)right);
}

static int medianMinutes(const Store *st) {
  int values[MAX_EX];
  int count = st->exCount;
  int i = 0;
  int j = 0;
  for (i = 0; i < count; i += 1) {
    values[i] = st->exercises[i].minutes;
  }
  for (i = 1; i < count; i += 1) {
    int key = values[i];
    j = i - 1;
    while (j >= 0 && values[j] > key) {
      values[j + 1] = values[j];
      j -= 1;
    }
    values[j + 1] = key;
  }
  if (count == 0) {
    return 0;
  }
  if (count % 2 == 1) {
    return values[count / 2];
  }
  return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static void topMuscle(const Store *st, char *out) {
  char names[6][MUSCLE_LEN];
  int counts[6];
  int best = 0;
  int bestCount = 0;
  int i = 0;
  int j = 0;
  for (i = 0; i < 6; i += 1) {
    strcpy(names[i], MUSCLE_NAMES[i]);
    counts[i] = 0;
  }
  qsort(names, 6, MUSCLE_LEN, cmpText);
  for (i = 0; i < st->exCount; i += 1) {
    for (j = 0; j < 6; j += 1) {
      if (strcmp(st->exercises[i].muscle, names[j]) == 0) {
        counts[j] += 1;
      }
    }
  }
  for (j = 0; j < 6; j += 1) {
    if (counts[j] > bestCount) {
      bestCount = counts[j];
      best = j;
    }
  }
  if (bestCount == 0) {
    strcpy(out, "-");
    return;
  }
  strcpy(out, names[best]);
}

static void logTotals(const Store *st, int *kcalOut, int *daysOut) {
  unsigned char seen[367];
  int total = 0;
  int days = 0;
  int i = 0;
  memset(seen, 0, sizeof(seen));
  for (i = 0; i < st->logCount; i += 1) {
    const Log *log = &st->logs[i];
    if (findEx(st, log->exid) < 0) {
      continue;
    }
    total += log->kcal;
    if (log->day >= 1 && log->day <= 366 && seen[log->day] == 0) {
      seen[log->day] = 1;
      days += 1;
    }
  }
  *kcalOut = total;
  *daysOut = days;
}

void cmdStats(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  int totalMinutes = 0;
  int totalIntensity = 0;
  int avgIntensity = 0;
  int totalKcal = 0;
  int dayCount = 0;
  char top[MUSCLE_LEN];
  int i = 0;
  (void)tokens;
  if (n != 1) {
    outputAdd(out, "ERR ARG");
    return;
  }
  for (i = 0; i < st->exCount; i += 1) {
    totalMinutes += st->exercises[i].minutes;
    totalIntensity += st->exercises[i].intensity;
  }
  if (st->exCount > 0) {
    avgIntensity = totalIntensity / st->exCount;
  }
  logTotals(st, &totalKcal, &dayCount);
  topMuscle(st, top);
  outputAdd(out, "STATS");
  outputAdd(out, "exercises %d", st->exCount);
  outputAdd(out, "capacity_minutes %d", totalMinutes);
  outputAdd(out, "avg_intensity %d", avgIntensity);
  outputAdd(out, "logged_kcal %d", totalKcal);
  outputAdd(out, "logged_days %d", dayCount);
  outputAdd(out, "median_minutes %d", medianMinutes(st));
  outputAdd(out, "top_muscle %s", top);
}
