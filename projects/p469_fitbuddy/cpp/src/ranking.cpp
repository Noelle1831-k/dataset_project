#include "app.hpp"

namespace fb {

static const char *METRICS[3] = {"cal", "intensity", "minutes"};

long long goalScore(const std::string &goal, const Exercise &ex) {
  if (goal == "loss") {
    return static_cast<long long>(ex.cal) * 2 + ex.minutes - static_cast<long long>(ex.intensity) * 3;
  }
  if (goal == "gain") {
    return static_cast<long long>(ex.intensity) * 4 + static_cast<long long>(ex.sets) * 2 + ex.cal;
  }
  if (goal == "endurance") {
    return static_cast<long long>(ex.minutes) * 2 + static_cast<long long>(ex.sets) * 5;
  }
  return static_cast<long long>(ex.intensity) * 2 + ex.minutes;
}

int metricValue(const Exercise &ex, const std::string &metric) {
  if (metric == "cal") {
    return ex.cal;
  }
  if (metric == "intensity") {
    return ex.intensity;
  }
  return ex.minutes;
}

static int metricRank(const std::string &metric) {
  for (int i = 0; i < 3; ++i) {
    if (metric == METRICS[i]) {
      return i;
    }
  }
  return -1;
}

std::vector<std::string> cmdRank(Store &st, const std::vector<std::string> &t) {
  std::vector<std::string> out;
  if (t.size() != 3) {
    out.push_back("ERR ARG");
    return out;
  }
  const std::string &metric = t[1];
  if (metricRank(metric) < 0) {
    out.push_back("ERR ARG");
    return out;
  }
  long long k = 0;
  if (!parseInt(t[2], k)) {
    out.push_back("ERR ARG");
    return out;
  }
  if (!inRange(k, 1, 20)) {
    out.push_back("ERR RANGE");
    return out;
  }
  std::vector<std::string> pool = sortedIds(st);
  std::string chosenMetric = metric;
  std::sort(pool.begin(), pool.end(), [&st, &chosenMetric](const std::string &a, const std::string &b) {
    int ia = findEx(st, a);
    int ib = findEx(st, b);
    int va = metricValue(st.exercises[ia], chosenMetric);
    int vb = metricValue(st.exercises[ib], chosenMetric);
    if (va != vb) {
      return va > vb;
    }
    return a < b;
  });
  size_t take = static_cast<size_t>(k);
  if (take > pool.size()) {
    take = pool.size();
  }
  out.push_back("RANK " + std::to_string(take));
  for (size_t i = 0; i < take; ++i) {
    int index = findEx(st, pool[i]);
    const Exercise &ex = st.exercises[index];
    out.push_back(ex.exid + " " + std::to_string(metricValue(ex, metric)));
  }
  return out;
}

std::vector<std::string> cmdPlan(Store &st, const std::vector<std::string> &t) {
  std::vector<std::string> out;
  if (t.size() != 2) {
    out.push_back("ERR ARG");
    return out;
  }
  long long n = 0;
  if (!parseInt(t[1], n)) {
    out.push_back("ERR ARG");
    return out;
  }
  if (!inRange(n, 1, 12)) {
    out.push_back("ERR RANGE");
    return out;
  }
  if (st.goal.empty()) {
    out.push_back("ERR NOGOAL");
    return out;
  }
  std::vector<std::string> pool = eligibleIds(st);
  if (pool.empty()) {
    out.push_back("ERR NOPOOL");
    return out;
  }
  std::sort(pool.begin(), pool.end(), [&st](const std::string &a, const std::string &b) {
    int ia = findEx(st, a);
    int ib = findEx(st, b);
    long long va = goalScore(st.goal, st.exercises[ia]);
    long long vb = goalScore(st.goal, st.exercises[ib]);
    if (va != vb) {
      return va > vb;
    }
    return a < b;
  });
  std::vector<std::string> chosen;
  std::vector<std::string> used;
  for (size_t i = 0; i < pool.size(); ++i) {
    if (static_cast<long long>(chosen.size()) >= n) {
      break;
    }
    int index = findEx(st, pool[i]);
    const std::string &muscle = st.exercises[index].muscle;
    if (std::find(used.begin(), used.end(), muscle) != used.end()) {
      continue;
    }
    used.push_back(muscle);
    chosen.push_back(pool[i]);
  }
  for (size_t i = 0; i < pool.size(); ++i) {
    if (static_cast<long long>(chosen.size()) >= n) {
      break;
    }
    if (std::find(chosen.begin(), chosen.end(), pool[i]) != chosen.end()) {
      continue;
    }
    chosen.push_back(pool[i]);
  }
  out.push_back("PLAN " + std::to_string(chosen.size()));
  long long totalMinutes = 0;
  long long totalKcal = 0;
  for (size_t i = 0; i < chosen.size(); ++i) {
    int index = findEx(st, chosen[i]);
    const Exercise &ex = st.exercises[index];
    long long score = goalScore(st.goal, ex);
    out.push_back(ex.exid + " " + ex.name + " " + ex.muscle + " "
                  + std::to_string(ex.intensity) + " " + std::to_string(ex.minutes)
                  + " " + std::to_string(score));
    totalMinutes += ex.minutes;
    totalKcal += (static_cast<long long>(ex.cal) * ex.minutes) / 30;
  }
  out.push_back("TOTAL " + std::to_string(totalMinutes) + " " + std::to_string(totalKcal));
  return out;
}

}  // namespace fb
