#include "app.hpp"

using namespace std;

string addEntity(World &w, const vector<string> &tokens) {
  if (tokens.size() != 7) {
    return "ERR ARGS";
  }
  const string &eid = tokens[1];
  if (!validId(eid)) {
    return "ERR SYNTAX";
  }
  if (!validKind(tokens[2])) {
    return "ERR ARGS";
  }
  if (worldFind(w, eid) != NULL) {
    return "ERR DUP";
  }
  long long x = 0;
  long long y = 0;
  long long hp = 0;
  long long score = 0;
  if (!parseIntArg(tokens, 3, 0, 98, x) || !parseIntArg(tokens, 4, 0, 98, y)) {
    return "ERR RANGE";
  }
  if (!parseIntArg(tokens, 5, 0, 1000000, hp) || !parseIntArg(tokens, 6, 0, 1000000, score)) {
    return "ERR RANGE";
  }
  if (static_cast<int>(w.entities.size()) >= MAX_ENTITIES) {
    return "ERR LIMIT";
  }
  Entity ent;
  ent.eid = eid;
  ent.kind = tokens[2];
  ent.x = static_cast<int>(x);
  ent.y = static_cast<int>(y);
  ent.hp = static_cast<int>(hp);
  ent.score = static_cast<int>(score);
  ent.active = 1;
  w.entities.push_back(ent);
  return "OK ADD " + eid;
}

string moveEntity(World &w, const vector<string> &tokens) {
  if (tokens.size() != 4) {
    return "ERR ARGS";
  }
  const string &eid = tokens[1];
  if (!validId(eid)) {
    return "ERR SYNTAX";
  }
  long long dx = 0;
  long long dy = 0;
  if (!parseIntArg(tokens, 2, -50, 50, dx) || !parseIntArg(tokens, 3, -50, 50, dy)) {
    return "ERR RANGE";
  }
  Entity *ent = worldFind(w, eid);
  if (ent == NULL) {
    return "ERR NOTFOUND";
  }
  if (!ent->active) {
    return "ERR INACTIVE";
  }
  ent->x = clampX(w, ent->x + static_cast<int>(dx));
  ent->y = clampY(w, ent->y + static_cast<int>(dy));
  char buf[128];
  snprintf(buf, sizeof(buf), "OK MOVE %s %d %d", eid.c_str(), ent->x, ent->y);
  return string(buf);
}

string shoot(World &w, const vector<string> &tokens) {
  if (tokens.size() != 4) {
    return "ERR ARGS";
  }
  const string &eid = tokens[1];
  if (!validId(eid)) {
    return "ERR SYNTAX";
  }
  long long power = 0;
  long long dy = 0;
  if (!parseIntArg(tokens, 2, 1, 1000, power) || !parseIntArg(tokens, 3, -10, 10, dy)) {
    return "ERR RANGE";
  }
  if (dy == 0) {
    return "ERR ARGS";
  }
  Entity *ent = worldFind(w, eid);
  if (ent == NULL) {
    return "ERR NOTFOUND";
  }
  if (!ent->active) {
    return "ERR INACTIVE";
  }
  if (static_cast<int>(w.shots.size()) >= MAX_PROJECTILES) {
    return "ERR LIMIT";
  }
  int pid = w.nextPid;
  w.nextPid = pid + 1;
  Shot shot;
  shot.pid = pid;
  shot.owner = eid;
  shot.x = ent->x;
  shot.y = ent->y;
  shot.dy = static_cast<int>(dy);
  shot.power = static_cast<int>(power);
  w.shots.push_back(shot);
  char buf[64];
  snprintf(buf, sizeof(buf), "OK SHOOT %d", pid);
  return string(buf);
}

Entity *pickTarget(World &w, const Shot &shot) {
  Entity *best = NULL;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active || ent.kind == "player") {
      continue;
    }
    if (ent.x != shot.x || ent.y != shot.y) {
      continue;
    }
    if (best == NULL || ent.eid < best->eid) {
      best = &ent;
    }
  }
  return best;
}

void resolveStep(World &w) {
  vector<Shot> survivors;
  for (size_t i = 0; i < w.shots.size(); i += 1) {
    Shot shot = w.shots[i];
    shot.y = shot.y + shot.dy;
    if (shot.y < 0 || shot.y >= w.height) {
      continue;
    }
    Entity *target = pickTarget(w, shot);
    if (target == NULL) {
      survivors.push_back(shot);
      continue;
    }
    target->hp = target->hp - shot.power;
    if (target->hp <= 0) {
      target->hp = 0;
      target->active = 0;
      w.score = w.score + target->score;
      w.kills = w.kills + 1;
    }
  }
  w.shots = survivors;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active) {
      continue;
    }
    if (ent.kind != "alien") {
      continue;
    }
    if (ent.y >= w.height - 1) {
      ent.active = 0;
      w.losses = w.losses + 1;
    }
  }
}

string step(World &w, const vector<string> &tokens) {
  if (tokens.size() != 2) {
    return "ERR ARGS";
  }
  long long n = 0;
  if (!parseIntArg(tokens, 1, 1, 50, n)) {
    return "ERR RANGE";
  }
  long long i = 0;
  while (i < n) {
    w.tick = w.tick + 1;
    resolveStep(w);
    i += 1;
  }
  char buf[64];
  snprintf(buf, sizeof(buf), "OK STEP %lld", w.tick);
  return string(buf);
}
