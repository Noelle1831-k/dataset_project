#include "common.hpp"

namespace engine {
using namespace std;

const vector<string> &resKeys() {
  static const vector<string> keys = {"food", "wood", "stone", "gold"};
  return keys;
}

const vector<string> &structTypes() {
  static const vector<string> types = {"housing", "temple", "marketplace"};
  return types;
}

bool isStructType(const string &value) {
  const vector<string> &types = structTypes();
  return find(types.begin(), types.end(), value) != types.end();
}

string eraName(int era) {
  if (era == 2) {
    return "bronze";
  }
  if (era == 3) {
    return "iron";
  }
  return "stone";
}

i64 clampValue(i64 value, i64 lo, i64 hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

static Resources baseProd(const string &type) {
  Resources out;
  if (type == "housing") {
    out.food = 4;
  } else if (type == "temple") {
    out.gold = 3;
  } else {
    out.wood = 2;
    out.gold = 4;
  }
  return out;
}

Resources domBaseCost(const string &type) {
  Resources out;
  if (type == "housing") {
    out.food = 10;
    out.wood = 20;
    out.stone = 5;
  } else if (type == "temple") {
    out.wood = 15;
    out.stone = 25;
    out.gold = 10;
  } else {
    out.wood = 30;
    out.gold = 15;
  }
  return out;
}

Resources domScaledCost(const string &type, int multiplier) {
  Resources base = domBaseCost(type);
  Resources out;
  out.food = base.food * multiplier;
  out.wood = base.wood * multiplier;
  out.stone = base.stone * multiplier;
  out.gold = base.gold * multiplier;
  return out;
}

State domNewState(int era, const Resources &res) {
  State state;
  state.turn = 0;
  state.era = era;
  state.res = res;
  state.happiness = domHappiness(vector<Structure>(), 0);
  return state;
}

Structure domNewStructure(const string &id, const string &type, int level) {
  Structure st;
  st.id = id;
  st.type = type;
  st.level = level;
  return st;
}

i64 domPopulation(const vector<Structure> &items) {
  i64 total = 0;
  for (const Structure &st : items) {
    if (st.type == "housing") {
      total += 10LL * st.level;
    } else if (st.type == "temple") {
      total += 3LL * st.level;
    } else {
      total += 5LL * st.level;
    }
  }
  return total;
}

i64 domHappiness(const vector<Structure> &items, int famine) {
  i64 temples = 0;
  i64 markets = 0;
  for (const Structure &st : items) {
    if (st.type == "temple") {
      temples += st.level;
    } else if (st.type == "marketplace") {
      markets += st.level;
    }
  }
  i64 base = 50 + temples * 6 + markets * 3 - famine * 10;
  i64 crowded = domPopulation(items) - 40;
  if (crowded > 0) {
    base -= crowded / 10;
  }
  return clampValue(base, 0, 100);
}

i64 domStructureValue(const Structure &st) {
  i64 unit = 0;
  if (st.type == "housing") {
    unit = 12;
  } else if (st.type == "temple") {
    unit = 20;
  } else {
    unit = 18;
  }
  return unit * st.level;
}

Resources domProduction(const Structure &st, int era) {
  Resources base = baseProd(st.type);
  i64 bp = 10000;
  if (era == 2) {
    bp = 11500;
  } else if (era == 3) {
    bp = 13000;
  }
  Resources out;
  out.food = base.food * st.level * bp / 10000;
  out.wood = base.wood * st.level * bp / 10000;
  out.stone = base.stone * st.level * bp / 10000;
  out.gold = base.gold * st.level * bp / 10000;
  return out;
}

i64 domOutputTotal(const Structure &st, int era) {
  Resources gains = domProduction(st, era);
  return gains.food + gains.wood + gains.stone + gains.gold;
}

i64 domCivScore(const vector<Structure> &items, const State &state) {
  i64 value = 0;
  for (const Structure &st : items) {
    value += domStructureValue(st);
  }
  i64 treasury = state.res.food + state.res.wood + state.res.stone + state.res.gold;
  return value + treasury / 10 + state.happiness / 2;
}

int domEraAfterScore(int era, i64 score) {
  if (era == 1 && score >= 250) {
    return 2;
  }
  if (era == 2 && score >= 700) {
    return 3;
  }
  return era;
}

}  // namespace engine
