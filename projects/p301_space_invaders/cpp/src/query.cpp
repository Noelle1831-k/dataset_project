#include "app.hpp"

using namespace std;

vector<string> queryEntity(World &w, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 2) {
    out.push_back("ERR ARGS");
    return out;
  }
  if (!validId(tokens[1])) {
    out.push_back("ERR SYNTAX");
    return out;
  }
  Entity *ent = worldFind(w, tokens[1]);
  if (ent == NULL) {
    out.push_back("ERR NOTFOUND");
    return out;
  }
  char buf[160];
  snprintf(buf, sizeof(buf), "ENTITY %s %s %d %d %d %d %d", ent->eid.c_str(), ent->kind.c_str(),
           ent->x, ent->y, ent->hp, ent->score, ent->active);
  out.push_back(string(buf));
  return out;
}

vector<Entity *> sortIds(vector<Entity *> rows) {
  for (size_t i = 1; i < rows.size(); i += 1) {
    Entity *key = rows[i];
    size_t j = i;
    while (j > 0 && rows[j - 1]->eid > key->eid) {
      rows[j] = rows[j - 1];
      j -= 1;
    }
    rows[j] = key;
  }
  return rows;
}

vector<string> queryKind(World &w, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 3) {
    out.push_back("ERR ARGS");
    return out;
  }
  if (!validKind(tokens[2])) {
    out.push_back("ERR ARGS");
    return out;
  }
  vector<Entity *> rows;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (ent.active && ent.kind == tokens[2]) {
      rows.push_back(&ent);
    }
  }
  rows = sortIds(rows);
  char buf[128];
  snprintf(buf, sizeof(buf), "LIST %s %d", tokens[2].c_str(), static_cast<int>(rows.size()));
  out.push_back(string(buf));
  for (size_t i = 0; i < rows.size(); i += 1) {
    snprintf(buf, sizeof(buf), "ROW %s %d %d %d %d", rows[i]->eid.c_str(), rows[i]->x, rows[i]->y,
             rows[i]->hp, rows[i]->score);
    out.push_back(string(buf));
  }
  return out;
}

bool inBox(const Entity &ent, int x0, int y0, int x1, int y1) {
  if (ent.x < x0 || ent.x > x1) {
    return false;
  }
  if (ent.y < y0 || ent.y > y1) {
    return false;
  }
  return true;
}

vector<string> queryRange(World &w, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() != 6) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long x0 = 0;
  long long y0 = 0;
  long long x1 = 0;
  long long y1 = 0;
  bool ok = parseIntArg(tokens, 2, 0, 98, x0) && parseIntArg(tokens, 3, 0, 98, y0);
  ok = ok && parseIntArg(tokens, 4, 0, 98, x1) && parseIntArg(tokens, 5, 0, 98, y1);
  if (!ok) {
    out.push_back("ERR RANGE");
    return out;
  }
  if (x0 > x1 || y0 > y1) {
    out.push_back("ERR ARGS");
    return out;
  }
  vector<Entity *> rows;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active) {
      continue;
    }
    if (inBox(ent, static_cast<int>(x0), static_cast<int>(y0), static_cast<int>(x1),
              static_cast<int>(y1))) {
      rows.push_back(&ent);
    }
  }
  rows = sortIds(rows);
  char buf[160];
  snprintf(buf, sizeof(buf), "BOX %lld %lld %lld %lld %d", x0, y0, x1, y1,
           static_cast<int>(rows.size()));
  out.push_back(string(buf));
  for (size_t i = 0; i < rows.size(); i += 1) {
    snprintf(buf, sizeof(buf), "ROW %s %s %d %d %d", rows[i]->eid.c_str(), rows[i]->kind.c_str(),
             rows[i]->x, rows[i]->y, rows[i]->hp);
    out.push_back(string(buf));
  }
  return out;
}

vector<string> dispatchQuery(World &w, const vector<string> &tokens) {
  vector<string> out;
  if (tokens.size() < 2) {
    out.push_back("ERR ARGS");
    return out;
  }
  if (tokens[1] == "kind") {
    return queryKind(w, tokens);
  }
  if (tokens[1] == "range") {
    return queryRange(w, tokens);
  }
  if (tokens[1] == "all") {
    if (tokens.size() != 2) {
      out.push_back("ERR ARGS");
      return out;
    }
    vector<Entity *> rows;
    for (size_t i = 0; i < w.entities.size(); i += 1) {
      if (w.entities[i].active) {
        rows.push_back(&w.entities[i]);
      }
    }
    rows = sortIds(rows);
    char buf[128];
    snprintf(buf, sizeof(buf), "ALL %d", static_cast<int>(rows.size()));
    out.push_back(string(buf));
    for (size_t i = 0; i < rows.size(); i += 1) {
      snprintf(buf, sizeof(buf), "ROW %s %s %d %d", rows[i]->eid.c_str(), rows[i]->kind.c_str(),
               rows[i]->hp, rows[i]->score);
      out.push_back(string(buf));
    }
    return out;
  }
  return queryEntity(w, tokens);
}
