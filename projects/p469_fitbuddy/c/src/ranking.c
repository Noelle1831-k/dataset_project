#include "app.h"

long long goalScore(const char *goal, const Exercise *ex) {
  if (strcmp(goal, "loss") == 0) {
    return (long long)ex->cal * 2 + ex->minutes - (long long)ex->intensity * 3;
  }
  if (strcmp(goal, "gain") == 0) {
    return (long long)ex->intensity * 4 + (long long)ex->sets * 2 + ex->cal;
  }
  if (strcmp(goal, "endurance") == 0) {
    return (long long)ex->minutes * 2 + (long long)ex->sets * 5;
  }
  return (long long)ex->intensity * 2 + ex->minutes;
}

int metricValue(const Exercise *ex, const char *metric) {
  if (strcmp(metric, "cal") == 0) {
    return ex->cal;
  }
  if (strcmp(metric, "intensity") == 0) {
    return ex->intensity;
  }
  return ex->minutes;
}

static long long keyValue(const Store *st, const char *id, const char *metric) {
  int index = findEx(st, id);
  const Exercise *ex = &st->exercises[index];
  if (metric != NULL) {
    return metricValue(ex, metric);
  }
  return goalScore(st->goal, ex);
}

static void sortIds(char ids[][ID_LEN], int count, const Store *st, const char *metric) {
  int i = 0;
  int j = 0;
  for (i = 1; i < count; i += 1) {
    char key[ID_LEN];
    long long kv = 0;
    strcpy(key, ids[i]);
    kv = keyValue(st, key, metric);
    j = i - 1;
    while (j >= 0) {
      long long jv = keyValue(st, ids[j], metric);
      bool move = false;
      if (jv == kv) {
        move = strcmp(ids[j], key) > 0;
      } else {
        move = jv < kv;
      }
      if (!move) {
        break;
      }
      strcpy(ids[j + 1], ids[j]);
      j -= 1;
    }
    strcpy(ids[j + 1], key);
  }
}

void cmdRank(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  char ids[MAX_EX][ID_LEN];
  int count = 0;
  int take = 0;
  int i = 0;
  long long k = 0;
  if (n != 3) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (strcmp(tokens[1], "cal") != 0 && strcmp(tokens[1], "intensity") != 0
      && strcmp(tokens[1], "minutes") != 0) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseLong(tokens[2], &k)) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!inRange(k, 1, 20)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  count = sortedIds(st, ids);
  sortIds(ids, count, st, tokens[1]);
  take = (int)k;
  if (take > count) {
    take = count;
  }
  outputAdd(out, "RANK %d", take);
  for (i = 0; i < take; i += 1) {
    int index = findEx(st, ids[i]);
    outputAdd(out, "%s %d", ids[i],
              metricValue(&st->exercises[index], tokens[1]));
  }
}

void cmdPlan(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  char ids[MAX_EX][ID_LEN];
  char chosen[MAX_EX][ID_LEN];
  char used[MUSCLE_LEN][MUSCLE_LEN];
  int poolCount = 0;
  int chosenCount = 0;
  int usedCount = 0;
  int totalMinutes = 0;
  int totalKcal = 0;
  long long request = 0;
  int i = 0;
  int limit = 0;
  if (n != 2) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseLong(tokens[1], &request)) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!inRange(request, 1, 12)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (st->goal[0] == '\0') {
    outputAdd(out, "ERR NOGOAL");
    return;
  }
  poolCount = eligibleIds(st, ids);
  if (poolCount == 0) {
    outputAdd(out, "ERR NOPOOL");
    return;
  }
  sortIds(ids, poolCount, st, NULL);
  limit = (int)request;
  for (i = 0; i < poolCount; i += 1) {
    int index = 0;
    bool seen = false;
    int j = 0;
    if (chosenCount >= limit) {
      break;
    }
    index = findEx(st, ids[i]);
    for (j = 0; j < usedCount; j += 1) {
      if (strcmp(used[j], st->exercises[index].muscle) == 0) {
        seen = true;
        break;
      }
    }
    if (seen) {
      continue;
    }
    strcpy(used[usedCount], st->exercises[index].muscle);
    usedCount += 1;
    strcpy(chosen[chosenCount], ids[i]);
    chosenCount += 1;
  }
  for (i = 0; i < poolCount; i += 1) {
    int j = 0;
    bool found = false;
    if (chosenCount >= limit) {
      break;
    }
    for (j = 0; j < chosenCount; j += 1) {
      if (strcmp(chosen[j], ids[i]) == 0) {
        found = true;
        break;
      }
    }
    if (found) {
      continue;
    }
    strcpy(chosen[chosenCount], ids[i]);
    chosenCount += 1;
  }
  outputAdd(out, "PLAN %d", chosenCount);
  for (i = 0; i < chosenCount; i += 1) {
    int index = findEx(st, chosen[i]);
    const Exercise *ex = &st->exercises[index];
    long long score = goalScore(st->goal, ex);
    outputAdd(out, "%s %s %s %d %d %lld", ex->exid, ex->name, ex->muscle,
              ex->intensity, ex->minutes, score);
    totalMinutes += ex->minutes;
    totalKcal += (int)((long long)ex->cal * ex->minutes / 30);
  }
  outputAdd(out, "TOTAL %d %d", totalMinutes, totalKcal);
}
