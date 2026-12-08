#include "common.hpp"

namespace engine {

bool jrn_full(const Journal& journal) {
  return jrn_size(journal) >= journal.capacity;
}

i64 jrn_size(const Journal& journal) {
  return static_cast<i64>(journal.records.size());
}

void jrn_record(Journal& journal, const std::string& hid, const std::string& vid,
                i64 energyBefore, i64 hpBefore, i64 damage) {
  StrikeRecord record;
  record.hid = hid;
  record.vid = vid;
  record.energyBefore = energyBefore;
  record.hpBefore = hpBefore;
  record.damage = damage;
  journal.records.push_back(record);
  journal.damages.push_back(damage);
}

i64 jrn_rollback(Journal& journal, Registry& registry, i64 count) {
  if (count <= 0 || count > jrn_size(journal)) {
    return -1;
  }
  i64 undone = 0;
  while (undone < count) {
    const StrikeRecord entry = journal.records.back();
    journal.records.pop_back();
    journal.damages.pop_back();
    Hero* hero = reg_findHero(registry, entry.hid);
    if (hero != nullptr) {
      hero->energy = entry.energyBefore;
      hero->strikes -= 1;
      hero->totalDamage -= entry.damage;
    }
    Villain* villain = reg_findVillain(registry, entry.vid);
    if (villain != nullptr) {
      villain->hp = entry.hpBefore;
      villain->strikes -= 1;
      villain->totalDamage -= entry.damage;
    }
    undone += 1;
  }
  return undone;
}

}  // namespace engine
