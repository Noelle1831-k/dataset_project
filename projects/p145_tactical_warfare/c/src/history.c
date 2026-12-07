#include "app.h"

void hist_clear(History *hist) {
  hist->count = 0;
}

void hist_push(History *hist, const Record *record) {
  if (hist->count >= MAX_RECORDS) {
    for (int i = 1; i < hist->count; i += 1) {
      hist->records[i - 1] = hist->records[i];
    }
    hist->count -= 1;
  }
  hist->records[hist->count] = *record;
  hist->count += 1;
}

int hist_depth(History *hist) {
  return hist->count;
}

bool replay(Battlefield *bf, const Record *record) {
  if (record->tag == 0) {
    bf_remove(bf, record->snap.uid);
    return true;
  }
  if (record->tag == 1) {
    Unit *unit = bf_get(bf, record->uid);
    if (unit == NULL) {
      return false;
    }
    unit->x = record->px;
    unit->y = record->py;
    unit->active = record->pactive;
    return true;
  }
  if (record->tag == 2) {
    Unit *attacker = bf_get(bf, record->uid);
    if (attacker != NULL) {
      attacker->active = record->attacker_active;
    }
    if (!bf_exists(bf, record->snap.uid)) {
      bf_restore(bf, &record->snap);
    } else {
      Unit *target = bf_get(bf, record->snap.uid);
      if (target != NULL) {
        target->hp = record->snap.hp;
        target->x = record->snap.x;
        target->y = record->snap.y;
        target->active = record->snap.active;
      }
    }
    if (record->killed) {
      bf->kills -= 1;
    }
    bf->tick -= 1;
    if (bf->tick < 0) {
      bf->tick = 0;
    }
    return true;
  }
  return false;
}

void hist_undo(Battlefield *bf, History *hist) {
  if (hist->count == 0) {
    printf("ERR EMPTY_HISTORY\n");
    return;
  }
  Record record = hist->records[hist->count - 1];
  hist->count -= 1;
  if (!replay(bf, &record)) {
    printf("ERR EMPTY_HISTORY\n");
    return;
  }
  printf("OK %d\n", bf->tick);
}
