#include "common.hpp"

namespace engine {
using namespace std;

static i64 resValue(const Resources &res, const string &key) {
  if (key == "food") {
    return res.food;
  }
  if (key == "wood") {
    return res.wood;
  }
  if (key == "stone") {
    return res.stone;
  }
  return res.gold;
}

string opsResourceTail(const State &state) {
  string out;
  for (const string &key : resKeys()) {
    if (!out.empty()) {
      out += " ";
    }
    out += key + "=" + to_string(resValue(state.res, key));
  }
  return out;
}

void opsAddResources(State &state, const Resources &gains) {
  state.res.food = min(kResCap, state.res.food + gains.food);
  state.res.wood = min(kResCap, state.res.wood + gains.wood);
  state.res.stone = min(kResCap, state.res.stone + gains.stone);
  state.res.gold = min(kResCap, state.res.gold + gains.gold);
}

void OperationEngine::pay(const Resources &cost) {
  if (state_.res.food < cost.food || state_.res.wood < cost.wood ||
      state_.res.stone < cost.stone || state_.res.gold < cost.gold) {
    throw CommandError("INSUFFICIENT");
  }
  state_.res.food -= cost.food;
  state_.res.wood -= cost.wood;
  state_.res.stone -= cost.stone;
  state_.res.gold -= cost.gold;
}

i64 OperationEngine::refresh(int famine) {
  state_.happiness = domHappiness(registry_.all(), famine);
  return state_.happiness;
}

string OperationEngine::build(const string &id, const string &type) {
  if (registry_.count() >= static_cast<size_t>(kMaxStructures)) {
    throw CommandError("RANGE");
  }
  if (registry_.has(id)) {
    throw CommandError("ALREADY_EXISTS");
  }
  pay(domScaledCost(type, 1));
  registry_.add(domNewStructure(id, type, 1));
  refresh();
  return "BUILD id=" + id + " type=" + type + " level=1 turn=" + to_string(state_.turn) + " " +
         opsResourceTail(state_);
}

string OperationEngine::upgrade(const string &id) {
  Structure &st = registry_.getMut(id);
  if (st.level >= kMaxLevel) {
    throw CommandError("RANGE");
  }
  pay(domScaledCost(st.type, st.level + 1));
  st.level += 1;
  refresh();
  return "UPGRADE id=" + id + " level=" + to_string(st.level) + " turn=" +
         to_string(state_.turn) + " " + opsResourceTail(state_);
}

string OperationEngine::demolish(const string &id) {
  const Structure &st = registry_.get(id);
  Resources base = domBaseCost(st.type);
  Resources refund;
  refund.food = base.food * st.level / 2;
  refund.wood = base.wood * st.level / 2;
  refund.stone = base.stone * st.level / 2;
  refund.gold = base.gold * st.level / 2;
  registry_.remove(id);
  opsAddResources(state_, refund);
  refresh();
  return "DEMOLISH id=" + id + " refund_food=" + to_string(refund.food) +
         " refund_wood=" + to_string(refund.wood) + " refund_stone=" + to_string(refund.stone) +
         " refund_gold=" + to_string(refund.gold) + " turn=" + to_string(state_.turn) + " " +
         opsResourceTail(state_);
}

vector<string> OperationEngine::tick(int turns) {
  vector<string> events;
  for (int step = 0; step < turns; ++step) {
    for (const Structure &st : registry_.all()) {
      opsAddResources(state_, domProduction(st, state_.era));
    }
    i64 need = (domPopulation(registry_.all()) + 2) / 4;
    int famine = 0;
    if (state_.res.food < need) {
      famine = 1;
      state_.res.food = 0;
    } else {
      state_.res.food -= need;
    }
    state_.turn += 1;
    refresh(famine);
    if (famine == 1) {
      events.push_back("EVENT turn=" + to_string(state_.turn) + " kind=famine need=" +
                       to_string(need));
    }
    i64 score = domCivScore(registry_.all(), state_);
    int next = domEraAfterScore(state_.era, score);
    if (next != state_.era) {
      state_.era = next;
      events.push_back("EVENT turn=" + to_string(state_.turn) + " kind=era era=" +
                       eraName(state_.era));
    }
  }
  string summary = "TICK turn=" + to_string(state_.turn) + " era=" + eraName(state_.era) +
                   " food=" + to_string(state_.res.food) + " wood=" + to_string(state_.res.wood) +
                   " stone=" + to_string(state_.res.stone) + " gold=" + to_string(state_.res.gold) +
                   " population=" + to_string(domPopulation(registry_.all())) +
                   " happiness=" + to_string(state_.happiness) +
                   " score=" + to_string(domCivScore(registry_.all(), state_));
  vector<string> lines;
  lines.push_back(summary);
  for (const string &event : events) {
    lines.push_back(event);
  }
  return lines;
}

}  // namespace engine
