#include "app.h"

int filterIds(const Store *st, const char *field, const char *value,
              char ids[][ID_LEN], char *err) {
  int total = sortedIds(st, ids);
  int keep = 0;
  int i = 0;
  if (strcmp(field, "all") == 0) {
    return total;
  }
  if (strcmp(field, "muscle") == 0) {
    char muscle[MUSCLE_LEN];
    if (!parseMuscle(value, muscle)) {
      strcpy(err, "ERR MUSCLE");
      return -1;
    }
    for (i = 0; i < total; i += 1) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && strcmp(st->exercises[index].muscle, muscle) == 0) {
        if (keep != i) {
          strcpy(ids[keep], ids[i]);
        }
        keep += 1;
      }
    }
    return keep;
  }
  if (strcmp(field, "equip") == 0) {
    int equip = 0;
    if (!parseEquip(value, &equip)) {
      strcpy(err, "ERR EQUIP");
      return -1;
    }
    for (i = 0; i < total; i += 1) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && st->exercises[index].equip == equip) {
        if (keep != i) {
          strcpy(ids[keep], ids[i]);
        }
        keep += 1;
      }
    }
    return keep;
  }
  if (strcmp(field, "intensity") == 0) {
    long long level = 0;
    if (!parseLong(value, &level) || level < 1 || level > 5) {
      strcpy(err, "ERR ARG");
      return -1;
    }
    for (i = 0; i < total; i += 1) {
      int index = findEx(st, ids[i]);
      if (index >= 0 && st->exercises[index].intensity == level) {
        if (keep != i) {
          strcpy(ids[keep], ids[i]);
        }
        keep += 1;
      }
    }
    return keep;
  }
  strcpy(err, "ERR ARG");
  return -1;
}

void cmdList(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  char ids[MAX_EX][ID_LEN];
  char err[MUSCLE_LEN];
  int rows = 0;
  int i = 0;
  err[0] = '\0';
  if (n == 2) {
    if (strcmp(tokens[1], "all") != 0) {
      outputAdd(out, "ERR ARG");
      return;
    }
    rows = filterIds(st, "all", "", ids, err);
  } else if (n == 3) {
    if (strcmp(tokens[1], "muscle") != 0 && strcmp(tokens[1], "equip") != 0
        && strcmp(tokens[1], "intensity") != 0) {
      outputAdd(out, "ERR ARG");
      return;
    }
    rows = filterIds(st, tokens[1], tokens[2], ids, err);
    if (rows < 0) {
      outputAdd(out, "%s", err);
      return;
    }
  } else {
    outputAdd(out, "ERR ARG");
    return;
  }
  outputAdd(out, "LIST %d", rows);
  for (i = 0; i < rows; i += 1) {
    int index = findEx(st, ids[i]);
    if (index < 0) {
      continue;
    }
    outputAdd(out, "%s %s %s %d", st->exercises[index].exid, st->exercises[index].name,
              st->exercises[index].muscle, st->exercises[index].intensity);
  }
}
