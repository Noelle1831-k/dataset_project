#include "app.h"

void pushRecord(Store *st, const HistRecord *rec) {
  int i = 0;
  if (st->histCount >= MAX_HIST) {
    for (i = 1; i < st->histCount; i += 1) {
      st->history[i - 1] = st->history[i];
    }
    st->histCount -= 1;
  }
  st->history[st->histCount] = *rec;
  st->histCount += 1;
}

static void undoAdd(Store *st, const HistRecord *rec) {
  removeEx(st, rec->exid);
}

static void undoUpdate(Store *st, const HistRecord *rec) {
  int index = findEx(st, rec->exid);
  Exercise *ex = NULL;
  if (index < 0) {
    return;
  }
  ex = &st->exercises[index];
  snprintf(ex->name, NAME_LEN, "%s", rec->name);
  snprintf(ex->muscle, MUSCLE_LEN, "%s", rec->muscle);
  ex->equip = rec->equip;
  ex->intensity = rec->intensity;
  ex->minutes = rec->minutes;
  ex->sets = rec->sets;
  ex->cal = rec->cal;
}

static void undoDelete(Store *st, const HistRecord *rec) {
  Exercise ex;
  if (findEx(st, rec->exid) >= 0) {
    return;
  }
  memset(&ex, 0, sizeof(ex));
  snprintf(ex.exid, ID_LEN, "%s", rec->exid);
  snprintf(ex.name, NAME_LEN, "%s", rec->name);
  snprintf(ex.muscle, MUSCLE_LEN, "%s", rec->muscle);
  ex.equip = rec->equip;
  ex.intensity = rec->intensity;
  ex.minutes = rec->minutes;
  ex.sets = rec->sets;
  ex.cal = rec->cal;
  addEx(st, &ex);
}

static void undoGoal(Store *st, const HistRecord *rec) {
  applyGoal(st, rec->goal, rec->level, rec->gEquip);
}

static void undoLog(Store *st, const HistRecord *rec) {
  int i = 0;
  int j = 0;
  for (i = st->logCount - 1; i >= 0; i -= 1) {
    const Log *cur = &st->logs[i];
    if (cur->day == rec->log.day && strcmp(cur->exid, rec->log.exid) == 0
        && cur->minutes == rec->log.minutes && cur->kcal == rec->log.kcal) {
      for (j = i; j + 1 < st->logCount; j += 1) {
        st->logs[j] = st->logs[j + 1];
      }
      st->logCount -= 1;
      return;
    }
  }
}

void undoOne(Store *st) {
  HistRecord rec;
  if (st->histCount <= 0) {
    return;
  }
  rec = st->history[st->histCount - 1];
  st->histCount -= 1;
  if (rec.kind == 1) {
    undoAdd(st, &rec);
  } else if (rec.kind == 2) {
    undoUpdate(st, &rec);
  } else if (rec.kind == 3) {
    undoDelete(st, &rec);
  } else if (rec.kind == 4) {
    undoGoal(st, &rec);
  } else if (rec.kind == 5) {
    undoLog(st, &rec);
  }
}

void cmdUndo(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  long long k = 0;
  long long remaining = 0;
  int done = 0;
  if (n != 2) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!parseLong(tokens[1], &k)) {
    outputAdd(out, "ERR ARG");
    return;
  }
  if (!inRange(k, 1, 20)) {
    outputAdd(out, "ERR RANGE");
    return;
  }
  remaining = k;
  while (remaining > 0 && st->histCount > 0) {
    undoOne(st);
    done += 1;
    remaining -= 1;
  }
  outputAdd(out, "UNDO %d", done);
}
