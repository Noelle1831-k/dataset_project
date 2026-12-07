#include "app.hpp"

Record::Record()
    : tag(-1), uid(""), snap(), px(0), py(0), pactive(0), killed(false),
      attackerActive(0) {
}

MutResult::MutResult() : line(""), hasRecord(false), record() {
}

void History::clear() {
  records.clear();
}

void History::push(const Record &record) {
  if (records.size() >= 4096) {
    records.erase(records.begin());
  }
  records.push_back(record);
}

bool History::empty() const {
  return records.empty();
}

int History::depth() const {
  return static_cast<int>(records.size());
}

bool replay(Battlefield &bf, const Record &record) {
  if (record.tag == 0) {
    bf.remove(record.snap.uid);
    return true;
  }
  if (record.tag == 1) {
    Unit *unit = bf.get(record.uid);
    if (unit == nullptr) {
      return false;
    }
    unit->x = record.px;
    unit->y = record.py;
    unit->active = record.pactive;
    return true;
  }
  if (record.tag == 2) {
    Unit *attacker = bf.get(record.uid);
    if (attacker != nullptr) {
      attacker->active = record.attackerActive;
    }
    if (!bf.exists(record.snap.uid)) {
      bf.restore(record.snap);
    } else {
      Unit *target = bf.get(record.snap.uid);
      if (target != nullptr) {
        target->hp = record.snap.hp;
        target->x = record.snap.x;
        target->y = record.snap.y;
        target->active = record.snap.active;
      }
    }
    if (record.killed) {
      bf.kills -= 1;
    }
    bf.tick -= 1;
    if (bf.tick < 0) {
      bf.tick = 0;
    }
    return true;
  }
  return false;
}

std::string undo(Battlefield &bf, History &history) {
  if (history.empty()) {
    return "ERR EMPTY_HISTORY";
  }
  Record record = history.records.back();
  history.records.pop_back();
  if (!replay(bf, record)) {
    return "ERR EMPTY_HISTORY";
  }
  return "OK " + std::to_string(bf.tick);
}
