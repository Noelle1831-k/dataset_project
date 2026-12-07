#include "app.hpp"

vector<string> cmdList(World &world, const vector<string> &toks) {
  if (toks.size() != 4) {
    return vector<string>{"ERR ARGS"};
  }
  int slot = slotIndex(toks[1]);
  if (slot < 0) {
    return vector<string>{"ERR DOMAIN"};
  }
  long long lo = 0;
  long long hi = 0;
  if (!parseUint(toks[2], lo)) {
    return vector<string>{"ERR INT"};
  }
  if (!parseUint(toks[3], hi)) {
    return vector<string>{"ERR INT"};
  }
  if (!inRange(lo, 1, 100) || !inRange(hi, 1, 100)) {
    return vector<string>{"ERR RANGE"};
  }
  if (lo > hi) {
    return vector<string>{"ERR RANGE"};
  }
  vector<Creature *> creatures = world.allCreatures();
  vector<Creature *> matches;
  for (size_t i = 0; i < creatures.size(); ++i) {
    int quality = creatures[i]->quality[slot];
    if (quality < (int)lo) {
      continue;
    }
    if (quality > (int)hi) {
      continue;
    }
    matches.push_back(creatures[i]);
  }
  vector<string> lines;
  lines.push_back("LIST " + to_string(matches.size()));
  for (size_t i = 0; i < matches.size(); ++i) {
    Creature *creature = matches[i];
    lines.push_back(creature->cid + " " +
                    to_string(creature->quality[slot]) + " " + creature->name);
  }
  return lines;
}
