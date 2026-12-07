#include "app.hpp"

int metricValue(const Creature &creature, int metric) {
  if (metric == 0) {
    return creature.power;
  } else if (metric == 1) {
    return creature.agility;
  } else if (metric == 2) {
    return creature.charm;
  } else if (metric == 3) {
    return creature.cost;
  }
  return creature.total;
}

vector<string> cmdTop(World &world, const vector<string> &toks) {
  if (toks.size() != 3) {
    return vector<string>{"ERR ARGS"};
  }
  long long k = 0;
  if (!parseUint(toks[1], k)) {
    return vector<string>{"ERR INT"};
  }
  if (!inRange(k, 1, 1000)) {
    return vector<string>{"ERR RANGE"};
  }
  int metric = metricIndex(toks[2]);
  if (metric < 0) {
    return vector<string>{"ERR DOMAIN"};
  }
  vector<Creature *> rows = world.allCreatures();
  sort(rows.begin(), rows.end(), [metric](Creature *left, Creature *right) {
    int a = metricValue(*left, metric);
    int b = metricValue(*right, metric);
    if (a != b) {
      return a > b;
    }
    return left->cid < right->cid;
  });
  size_t limit = (size_t)k;
  if (rows.size() < limit) {
    limit = rows.size();
  }
  vector<string> lines;
  lines.push_back("TOP " + to_string(limit));
  for (size_t i = 0; i < limit; ++i) {
    Creature *creature = rows[i];
    lines.push_back(creature->cid + " " +
                    to_string(metricValue(*creature, metric)) + " " +
                    creature->name);
  }
  return lines;
}
