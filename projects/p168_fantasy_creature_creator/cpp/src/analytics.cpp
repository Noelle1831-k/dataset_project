#include "app.hpp"

static const int COLOR_POWER[6] = {5, 0, 0, 0, 9, 0};
static const int COLOR_AGILITY[6] = {0, 5, 0, 0, 0, 7};
static const int COLOR_CHARM[6] = {0, 0, 5, 7, 0, 0};
static const int PATTERN_MULT[4] = {100, 110, 120, 130};
static const int PATTERN_CHARM[4] = {0, 3, 5, 8};

int tierOf(int total) {
  if (total >= 400) {
    return 3;
  } else if (total >= 280) {
    return 2;
  } else if (total >= 180) {
    return 1;
  }
  return 0;
}

void derive(Creature &creature) {
  int head = creature.quality[0];
  int body = creature.quality[1];
  int wings = creature.quality[2];
  int tail = creature.quality[3];
  int ci = creature.color;
  int pi = creature.pattern;
  int base = 2 * head + 3 * body + 2 * wings + tail;
  creature.cost = base * PATTERN_MULT[pi] / 100;
  creature.power = 2 * head + body + wings + COLOR_POWER[ci];
  creature.agility = head + 2 * wings + tail + COLOR_AGILITY[ci];
  creature.charm = body + 2 * tail + wings + COLOR_CHARM[ci] + PATTERN_CHARM[pi];
  creature.total = creature.power + creature.agility + creature.charm;
}

void rewriteQuality(Creature &creature, int slot, int quality) {
  creature.quality[slot] = quality;
  derive(creature);
}

int medianCost(const vector<Creature *> &creatures) {
  if (creatures.empty()) {
    return 0;
  }
  vector<int> costs;
  for (size_t i = 0; i < creatures.size(); ++i) {
    costs.push_back(creatures[i]->cost);
  }
  sort(costs.begin(), costs.end());
  int idx = ((int)costs.size() - 1) / 2;
  return costs[(size_t)idx];
}

vector<string> cmdStats(World &world) {
  vector<Creature *> creatures = world.allCreatures();
  int n = (int)creatures.size();
  int meanCost = 0;
  int meanPower = 0;
  int median = 0;
  int minPower = 0;
  int maxPower = 0;
  if (n > 0) {
    meanCost = world.totalCost / n;
    meanPower = world.sumOf("power") / n;
    median = medianCost(creatures);
    minPower = creatures[0]->power;
    maxPower = creatures[0]->power;
    for (int i = 0; i < n; ++i) {
      int value = creatures[(size_t)i]->power;
      if (value < minPower) {
        minPower = value;
      }
      if (value > maxPower) {
        maxPower = value;
      }
    }
  }
  int tiers[4] = {0, 0, 0, 0};
  int colors[6] = {0, 0, 0, 0, 0, 0};
  int patterns[4] = {0, 0, 0, 0};
  for (int i = 0; i < n; ++i) {
    Creature *c = creatures[(size_t)i];
    tiers[tierOf(c->total)] += 1;
    colors[c->color] += 1;
    patterns[c->pattern] += 1;
  }
  vector<string> lines;
  lines.push_back("STATS count=" + to_string(n) + " cost=" +
                  to_string(world.totalCost) + " free=" +
                  to_string(world.freeBudget()));
  lines.push_back("MEAN cost=" + to_string(meanCost) + " power=" +
                  to_string(meanPower));
  lines.push_back("MEDIAN cost=" + to_string(median));
  lines.push_back("RANGE power " + to_string(minPower) + " " +
                  to_string(maxPower));
  lines.push_back("TIERS common=" + to_string(tiers[0]) + " rare=" +
                  to_string(tiers[1]) + " epic=" + to_string(tiers[2]) +
                  " legendary=" + to_string(tiers[3]));
  string colorLine = "COLORS";
  const char *colorNames[6] = {"red", "blue", "green", "violet", "gold", "silver"};
  for (int i = 0; i < 6; ++i) {
    colorLine += " " + string(colorNames[i]) + "=" + to_string(colors[i]);
  }
  lines.push_back(colorLine);
  string patternLine = "PATTERNS";
  const char *patternNames[4] = {"plain", "striped", "spotted", "swirl"};
  for (int i = 0; i < 4; ++i) {
    patternLine += " " + string(patternNames[i]) + "=" + to_string(patterns[i]);
  }
  lines.push_back(patternLine);
  return lines;
}
