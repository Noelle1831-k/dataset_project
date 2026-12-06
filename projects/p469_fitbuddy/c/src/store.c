#include "app.h"

void storeInit(Store *st) {
  st->exCount = 0;
  st->logCount = 0;
  st->histCount = 0;
  st->goal[0] = '\0';
  st->level = 0;
  st->equip = 0;
}

int findEx(const Store *st, const char *exid) {
  int i = 0;
  for (i = 0; i < st->exCount; i += 1) {
    if (strcmp(st->exercises[i].exid, exid) == 0) {
      return i;
    }
  }
  return -1;
}

void addEx(Store *st, const Exercise *ex) {
  if (st->exCount >= MAX_EX) {
    return;
  }
  st->exercises[st->exCount] = *ex;
  st->exCount += 1;
}

int removeEx(Store *st, const char *exid) {
  int index = findEx(st, exid);
  int i = 0;
  if (index < 0) {
    return 0;
  }
  for (i = index; i + 1 < st->exCount; i += 1) {
    st->exercises[i] = st->exercises[i + 1];
  }
  st->exCount -= 1;
  return 1;
}

int sortedIds(const Store *st, char ids[][ID_LEN]) {
  int count = 0;
  int i = 0;
  int j = 0;
  for (i = 0; i < st->exCount; i += 1) {
    strcpy(ids[i], st->exercises[i].exid);
  }
  count = st->exCount;
  for (i = 1; i < count; i += 1) {
    char key[ID_LEN];
    strcpy(key, ids[i]);
    j = i - 1;
    while (j >= 0 && strcmp(ids[j], key) > 0) {
      strcpy(ids[j + 1], ids[j]);
      j -= 1;
    }
    strcpy(ids[j + 1], key);
  }
  return count;
}

int eligibleIds(const Store *st, char ids[][ID_LEN]) {
  int cap = intensityCap(st->level);
  int total = sortedIds(st, ids);
  int keep = 0;
  int i = 0;
  for (i = 0; i < total; i += 1) {
    int index = findEx(st, ids[i]);
    if (index < 0) {
      continue;
    }
    const Exercise *ex = &st->exercises[index];
    if (ex->intensity > cap) {
      continue;
    }
    if (ex->equip != 0 && ex->equip != st->equip) {
      continue;
    }
    strcpy(ids[keep], ids[i]);
    keep += 1;
  }
  return keep;
}

void applyGoal(Store *st, const char *goal, int level, int equip) {
  strcpy(st->goal, goal);
  st->level = level;
  st->equip = equip;
}
