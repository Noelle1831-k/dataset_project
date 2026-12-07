#include "app.hpp"

void pushEntry(World &world, const HistoryEntry &entry) {
  world.history.push_back(entry);
}

bool undoOne(World &world) {
  if (world.history.empty()) {
    return false;
  }
  HistoryEntry entry = world.history.back();
  world.history.pop_back();
  if (entry.kind == "add") {
    Creature dropped;
    world.remove(entry.cid, dropped);
    return true;
  }
  if (entry.kind == "update") {
    Creature *creature = world.find(entry.cid);
    if (creature != NULL) {
      int current = creature->cost;
      rewriteQuality(*creature, entry.slot, entry.oldQuality);
      world.totalCost += creature->cost - current;
    }
    return true;
  }
  if (entry.kind == "delete") {
    world.insert(entry.snapshot);
    return true;
  }
  return false;
}

vector<string> cmdUndo(World &world, const vector<string> &toks) {
  if (toks.size() != 2) {
    return vector<string>{"ERR ARGS"};
  }
  long long n = 0;
  if (!parseUint(toks[1], n)) {
    return vector<string>{"ERR INT"};
  }
  if (n > 1000) {
    return vector<string>{"ERR RANGE"};
  }
  int applied = 0;
  while (applied < n) {
    if (!undoOne(world)) {
      break;
    }
    applied += 1;
  }
  return vector<string>{"OK UNDO " + to_string(applied)};
}
