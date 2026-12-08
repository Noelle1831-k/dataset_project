#include "common.h"

bool jrn_full(const Journal *journal) {
  return journal->count >= JOURNAL_CAP;
}

int64_t jrn_size(const Journal *journal) {
  return (int64_t)journal->count;
}

bool jrn_record(Journal *journal, const char *hid, const char *vid,
                int64_t energy_before, int64_t hp_before, int64_t damage) {
  if (journal->count >= JOURNAL_CAP) {
    return false;
  }
  StrikeRecord *record = &journal->records[journal->count];
  snprintf(record->hid, sizeof(record->hid), "%s", hid);
  snprintf(record->vid, sizeof(record->vid), "%s", vid);
  record->energy_before = energy_before;
  record->hp_before = hp_before;
  record->damage = damage;
  journal->damages[journal->count] = damage;
  journal->count++;
  return true;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t count) {
  if (count <= 0 || count > journal->count) {
    return -1;
  }
  int64_t undone = 0;
  while (undone < count) {
    const StrikeRecord record = journal->records[journal->count - 1];
    journal->count--;
    Hero *hero = reg_find_hero(registry, record.hid);
    if (hero != NULL) {
      hero->energy = record.energy_before;
      hero->strikes--;
      hero->total_damage -= record.damage;
    }
    Villain *villain = reg_find_villain(registry, record.vid);
    if (villain != NULL) {
      villain->hp = record.hp_before;
      villain->strikes--;
      villain->total_damage -= record.damage;
    }
    undone++;
  }
  return undone;
}
