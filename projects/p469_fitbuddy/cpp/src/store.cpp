#include "app.hpp"

namespace fb {

void initStore(Store &st) {
  st.exercises.clear();
  st.logs.clear();
  st.history.clear();
  st.goal.clear();
  st.level = 0;
  st.equip = 0;
}

int findEx(const Store &st, const std::string &exid) {
  for (size_t i = 0; i < st.exercises.size(); ++i) {
    if (st.exercises[i].exid == exid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

void addEx(Store &st, const Exercise &ex) {
  st.exercises.push_back(ex);
}

bool removeEx(Store &st, const std::string &exid) {
  int index = findEx(st, exid);
  if (index < 0) {
    return false;
  }
  st.exercises.erase(st.exercises.begin() + index);
  return true;
}

std::vector<std::string> sortedIds(const Store &st) {
  std::vector<std::string> ids;
  for (size_t i = 0; i < st.exercises.size(); ++i) {
    ids.push_back(st.exercises[i].exid);
  }
  std::sort(ids.begin(), ids.end());
  return ids;
}

std::vector<std::string> eligibleIds(const Store &st) {
  int cap = intensityCap(st.level);
  std::vector<std::string> ids = sortedIds(st);
  std::vector<std::string> picked;
  for (size_t i = 0; i < ids.size(); ++i) {
    int index = findEx(st, ids[i]);
    if (index < 0) {
      continue;
    }
    const Exercise &ex = st.exercises[index];
    if (ex.intensity > cap) {
      continue;
    }
    if (ex.equip != 0 && ex.equip != st.equip) {
      continue;
    }
    picked.push_back(ex.exid);
  }
  return picked;
}

void applyGoal(Store &st, const std::string &goal, int level, int equip) {
  st.goal = goal;
  st.level = level;
  st.equip = equip;
}

}  // namespace fb
