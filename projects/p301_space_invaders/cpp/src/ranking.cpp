#include "app.hpp"

using namespace std;

bool better(const Entity &a, const Entity &b) {
  if (a.score != b.score) {
    return a.score > b.score;
  }
  if (a.hp != b.hp) {
    return a.hp > b.hp;
  }
  return a.eid < b.eid;
}

vector<Entity *> selectionSort(vector<Entity *> rows) {
  size_t n = rows.size();
  size_t i = 0;
  while (i + 1 < n) {
    size_t best = i;
    size_t j = i + 1;
    while (j < n) {
      if (better(*rows[j], *rows[best])) {
        best = j;
      }
      j += 1;
    }
    if (best != i) {
      Entity *tmp = rows[i];
      rows[i] = rows[best];
      rows[best] = tmp;
    }
    i += 1;
  }
  return rows;
}

vector<string> rankCommand(World &w, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 2) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long k = 0;
  if (!parseIntArg(tokens, 1, 1, 100, k)) {
    out.push_back("ERR RANGE");
    return out;
  }
  vector<Entity *> rows;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active || ent.kind == "player") {
      continue;
    }
    rows.push_back(&ent);
  }
  rows = selectionSort(rows);
  long long take = k;
  if (take > static_cast<long long>(rows.size())) {
    take = static_cast<long long>(rows.size());
  }
  char buf[160];
  snprintf(buf, sizeof(buf), "RANK %lld", take);
  out.push_back(string(buf));
  long long pos = 1;
  for (size_t i = 0; i < rows.size(); i += 1) {
    if (pos > take) {
      break;
    }
    snprintf(buf, sizeof(buf), "TOP %lld %s %d %d %d", pos, rows[i]->eid.c_str(), rows[i]->score,
             rows[i]->hp, rows[i]->y);
    out.push_back(string(buf));
    pos += 1;
  }
  return out;
}

Entity *topOne(World &w) {
  Entity *best = NULL;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active) {
      continue;
    }
    if (best == NULL || better(ent, *best)) {
      best = &ent;
    }
  }
  return best;
}
