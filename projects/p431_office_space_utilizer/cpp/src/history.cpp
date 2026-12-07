#include "app.hpp"

using namespace std;

namespace app {

int History::depth() const {
  return static_cast<int>(records.size());
}

void History::push(const string &op, const Snapshot &snap, int previous) {
  if (static_cast<int>(records.size()) >= MAX_HISTORY) {
    records.erase(records.begin());
  }
  Entry entry;
  entry.op = op;
  entry.room = snap;
  entry.previous = previous;
  records.push_back(entry);
}

bool History::pop(Entry &out) {
  if (records.empty()) {
    return false;
  }
  out = records.back();
  records.pop_back();
  return true;
}

string undo_line(History &journal, Store &store) {
  if (journal.depth() == 0) {
    return ERR_EMPTY;
  }
  Entry entry;
  if (!journal.pop(entry)) {
    return ERR_EMPTY;
  }
  if (entry.op == "add") {
    store.drop(entry.room.id);
    return "OK UNDO " + entry.room.id;
  }
  if (entry.op == "occ") {
    Room *room = store.get(entry.room.id);
    if (room == nullptr) {
      return ERR_EMPTY;
    }
    room->occupancy = entry.previous;
    return "OK UNDO " + entry.room.id;
  }
  if (entry.op == "del") {
    store.restore(entry.room);
    return "OK UNDO " + entry.room.id;
  }
  return ERR_EMPTY;
}

}  // namespace app
