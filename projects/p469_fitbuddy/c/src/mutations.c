#include "app.h"

void cmdAddEx(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  Exercise ex;
  long long numbers[4];
  long long intensity = 0;
  long long minutes = 0;
  long long sets = 0;
  long long cal = 0;
  int equip = 0;
  int i = 0;
  if (n != 9) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!validId(tokens[1])) {
    outputAdd(out, "ERR ID");
    return;
  }
  if (strlen(tokens[2]) < 1 || strlen(tokens[2]) > 24) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseMuscle(tokens[3], ex.muscle)) {
    outputAdd(out, "ERR MUSCLE");
    return;
  }
  if (!parseEquip(tokens[4], &equip)) {
    outputAdd(out, "ERR EQUIP");
    return;
  }
  for (i = 0; i < 4; i += 1) {
    if (!parseLong(tokens[5 + i], &numbers[i])) {
      outputAdd(out, "ERR ARG");
      return;
    }
  }
  intensity = numbers[0];
  minutes = numbers[1];
  sets = numbers[2];
  cal = numbers[3];
  if (!inRange(intensity, 1, 5) || !inRange(minutes, 5, 180)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (!inRange(sets, 1, 10) || !inRange(cal, 0, 500)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (findEx(st, tokens[1]) >= 0) {
    outputAdd(out, "ERR DUP");
    return;
  }
  snprintf(ex.exid, ID_LEN, "%s", tokens[1]);
  snprintf(ex.name, NAME_LEN, "%s", tokens[2]);
  ex.equip = equip;
  ex.intensity = (int)intensity;
  ex.minutes = (int)minutes;
  ex.sets = (int)sets;
  ex.cal = (int)cal;
  addEx(st, &ex);
  {
    HistRecord rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 1;
    snprintf(rec.exid, ID_LEN, "%s", ex.exid);
    pushRecord(st, &rec);
  }
  outputAdd(out, "OK ADDEX %s", tokens[1]);
}

void cmdUpdEx(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  long long numbers[4];
  long long intensity = 0;
  long long minutes = 0;
  long long sets = 0;
  long long cal = 0;
  int index = -1;
  Exercise *ex = NULL;
  int i = 0;
  if (n != 6) {
    outputAdd(out, "ERR ARG");
    return;
  }
  for (i = 0; i < 4; i += 1) {
    if (!parseLong(tokens[2 + i], &numbers[i])) {
      outputAdd(out, "ERR ARG");
      return;
    }
  }
  intensity = numbers[0];
  minutes = numbers[1];
  sets = numbers[2];
  cal = numbers[3];
  if (!inRange(intensity, 1, 5) || !inRange(minutes, 5, 180)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (!inRange(sets, 1, 10) || !inRange(cal, 0, 500)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (!validId(tokens[1])) {
    outputAdd(out, "ERR ID");
    return;
  }
  index = findEx(st, tokens[1]);
  if (index < 0) {
    outputAdd(out, "ERR NOEX");
    return;
  }
  ex = &st->exercises[index];
  {
    HistRecord rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 2;
    snprintf(rec.exid, ID_LEN, "%s", ex->exid);
    snprintf(rec.name, NAME_LEN, "%s", ex->name);
    snprintf(rec.muscle, MUSCLE_LEN, "%s", ex->muscle);
    rec.equip = ex->equip;
    rec.intensity = ex->intensity;
    rec.minutes = ex->minutes;
    rec.sets = ex->sets;
    rec.cal = ex->cal;
    pushRecord(st, &rec);
  }
  ex->intensity = (int)intensity;
  ex->minutes = (int)minutes;
  ex->sets = (int)sets;
  ex->cal = (int)cal;
  outputAdd(out, "OK UPDEX %s", tokens[1]);
}

void cmdDelEx(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  int index = -1;
  HistRecord rec;
  if (n != 2) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!validId(tokens[1])) {
    outputAdd(out, "ERR ID");
    return;
  }
  index = findEx(st, tokens[1]);
  if (index < 0) {
    outputAdd(out, "ERR NOEX");
    return;
  }
  memset(&rec, 0, sizeof(rec));
  rec.kind = 3;
  snprintf(rec.exid, ID_LEN, "%s", st->exercises[index].exid);
  snprintf(rec.name, NAME_LEN, "%s", st->exercises[index].name);
  snprintf(rec.muscle, MUSCLE_LEN, "%s", st->exercises[index].muscle);
  rec.equip = st->exercises[index].equip;
  rec.intensity = st->exercises[index].intensity;
  rec.minutes = st->exercises[index].minutes;
  rec.sets = st->exercises[index].sets;
  rec.cal = st->exercises[index].cal;
  pushRecord(st, &rec);
  removeEx(st, tokens[1]);
  outputAdd(out, "OK DELEX %s", tokens[1]);
}

void cmdSetGoal(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  char goal[MUSCLE_LEN];
  int level = 0;
  int equip = 0;
  HistRecord rec;
  if (n != 4) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseGoal(tokens[1], goal)) {
    outputAdd(out, "ERR GOAL");
    return;
  }
  if (!parseLevel(tokens[2], &level)) {
    outputAdd(out, "ERR LEVEL");
    return;
  }
  if (!parseEquip(tokens[3], &equip)) {
    outputAdd(out, "ERR EQUIP");
    return;
  }
  memset(&rec, 0, sizeof(rec));
  rec.kind = 4;
  snprintf(rec.goal, MUSCLE_LEN, "%s", st->goal);
  rec.level = st->level;
  rec.gEquip = st->equip;
  pushRecord(st, &rec);
  applyGoal(st, goal, level, equip);
  outputAdd(out, "OK GOAL %s %s %s", goal, tokens[2], tokens[3]);
}

void cmdLog(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  long long day = 0;
  long long minutes = 0;
  long long kcal = 0;
  int index = -1;
  Log log;
  HistRecord rec;
  if (n != 4) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseLong(tokens[1], &day) || !parseLong(tokens[3], &minutes)) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!inRange(day, 1, 366) || !inRange(minutes, 1, 300)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  if (!validId(tokens[2])) {
    outputAdd(out, "ERR ID");
    return;
  }
  index = findEx(st, tokens[2]);
  if (index < 0) {
    outputAdd(out, "ERR NOEX");
    return;
  }
  kcal = (long long)st->exercises[index].cal * minutes / 30;
  memset(&log, 0, sizeof(log));
  log.day = (int)day;
  snprintf(log.exid, ID_LEN, "%s", tokens[2]);
  log.minutes = (int)minutes;
  log.kcal = (int)kcal;
  if (st->logCount < MAX_LOG) {
    st->logs[st->logCount] = log;
    st->logCount += 1;
  }
  memset(&rec, 0, sizeof(rec));
  rec.kind = 5;
  rec.log = log;
  pushRecord(st, &rec);
  outputAdd(out, "OK LOG %lld %s %lld", day, tokens[2], kcal);
}
