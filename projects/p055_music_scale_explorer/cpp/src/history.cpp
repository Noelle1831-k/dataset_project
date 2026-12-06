#include "app.hpp"

History::History() : records() {}

std::size_t History::depth() const { return records.size(); }

bool History::push(const Record &record) {
  if (record.kind < 0) {
    return false;
  }
  if (records.size() >= 256) {
    records.erase(records.begin());
  }
  records.push_back(record);
  return true;
}

bool History::pop(Record &out) {
  if (records.empty()) {
    return false;
  }
  out = records.back();
  records.pop_back();
  return true;
}

int History::undo(Store &store, int steps) {
  int applied = 0;
  while (applied < steps) {
    Record record;
    if (!pop(record)) {
      break;
    }
    if (record.kind == 0) {
      Scale gone;
      store.remove(record.id, gone);
    } else if (record.kind == 1) {
      if (record.hasSnapshot) {
        store.restore(record.snapshot);
      }
    } else if (record.kind == 2) {
      Scale *scale = store.get(record.id);
      if (scale != NULL) {
        int raw = scale->root - record.delta;
        scale->root = ((raw % 12) + 12) % 12;
        scale->rev += 1;
      }
    } else if (record.kind == 3) {
      Scale *scale = store.get(record.id);
      if (scale != NULL) {
        if (scale->plays > 0) {
          scale->plays -= 1;
        }
        scale->rev += 1;
      }
    }
    applied += 1;
  }
  return applied;
}
