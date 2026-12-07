#include "app.hpp"

vector<string> cmdInit(World &world, const vector<string> &toks) {
  if (toks.size() != 3) {
    return vector<string>{"ERR ARGS"};
  }
  long long capacity = 0;
  long long budget = 0;
  if (!parseUint(toks[1], capacity) || !parseUint(toks[2], budget)) {
    return vector<string>{"ERR INT"};
  }
  if (!inRange(capacity, 1, 1000)) {
    return vector<string>{"ERR RANGE"};
  }
  if (!inRange(budget, 0, 100000000LL)) {
    return vector<string>{"ERR RANGE"};
  }
  world.reset((int)capacity, (int)budget);
  return vector<string>{"OK INIT " + to_string(capacity) + " " +
                        to_string(budget)};
}

vector<string> cmdAdd(World &world, const vector<string> &toks) {
  if (toks.size() != 9) {
    return vector<string>{"ERR ARGS"};
  }
  string cid = toks[1];
  if (!validId(cid)) {
    return vector<string>{"ERR DOMAIN"};
  }
  string name = toks[2];
  if (!validName(name)) {
    return vector<string>{"ERR DOMAIN"};
  }
  int qualities[4] = {0, 0, 0, 0};
  for (int idx = 0; idx < 4; ++idx) {
    string partName;
    int quality = 0;
    string code;
    if (!parsePartChecked(toks[(size_t)(3 + idx)], partName, quality, code)) {
      return vector<string>{"ERR " + code};
    }
    qualities[idx] = quality;
  }
  int ci = colorIndex(toks[7]);
  if (ci < 0) {
    return vector<string>{"ERR DOMAIN"};
  }
  int pi = patternIndex(toks[8]);
  if (pi < 0) {
    return vector<string>{"ERR DOMAIN"};
  }
  if (world.find(cid) != NULL) {
    return vector<string>{"ERR DUP"};
  }
  if (world.isFull()) {
    return vector<string>{"ERR FULL"};
  }
  Creature creature;
  creature.cid = cid;
  creature.name = name;
  creature.color = ci;
  creature.pattern = pi;
  for (int i = 0; i < 4; ++i) {
    creature.quality[i] = qualities[i];
  }
  derive(creature);
  if (world.totalCost + creature.cost > world.budget) {
    return vector<string>{"ERR BUDGET"};
  }
  world.insert(creature);
  HistoryEntry entry;
  entry.kind = "add";
  entry.cid = cid;
  pushEntry(world, entry);
  return vector<string>{"OK ADD " + cid + " " + to_string(creature.cost)};
}

vector<string> cmdUpdate(World &world, const vector<string> &toks) {
  if (toks.size() != 4) {
    return vector<string>{"ERR ARGS"};
  }
  int slot = slotIndex(toks[2]);
  if (slot < 0) {
    return vector<string>{"ERR DOMAIN"};
  }
  long long quality = 0;
  if (!parseUint(toks[3], quality)) {
    return vector<string>{"ERR INT"};
  }
  if (!inRange(quality, 1, 100)) {
    return vector<string>{"ERR RANGE"};
  }
  Creature *creature = world.find(toks[1]);
  if (creature == NULL) {
    return vector<string>{"ERR NOENT"};
  }
  int oldCost = creature->cost;
  int oldQuality = creature->quality[slot];
  rewriteQuality(*creature, slot, (int)quality);
  int delta = creature->cost - oldCost;
  if (world.totalCost + delta > world.budget) {
    rewriteQuality(*creature, slot, oldQuality);
    return vector<string>{"ERR BUDGET"};
  }
  world.totalCost += delta;
  HistoryEntry entry;
  entry.kind = "update";
  entry.cid = creature->cid;
  entry.slot = slot;
  entry.oldQuality = oldQuality;
  entry.oldCost = oldCost;
  pushEntry(world, entry);
  return vector<string>{"OK UPDATE " + creature->cid + " " +
                        to_string(oldCost) + " " + to_string(creature->cost)};
}

vector<string> cmdDelete(World &world, const vector<string> &toks) {
  if (toks.size() != 2) {
    return vector<string>{"ERR ARGS"};
  }
  string cid = toks[1];
  if (!validId(cid)) {
    return vector<string>{"ERR DOMAIN"};
  }
  Creature removed;
  if (!world.remove(cid, removed)) {
    return vector<string>{"ERR NOENT"};
  }
  HistoryEntry entry;
  entry.kind = "delete";
  entry.cid = cid;
  entry.snapshot = removed;
  pushEntry(world, entry);
  return vector<string>{"OK DELETE " + cid + " " + to_string(removed.cost)};
}
