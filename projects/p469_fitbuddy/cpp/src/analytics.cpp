#include "app.hpp"

#include <map>
#include <set>

namespace fb {

static int medianMinutes(const Store &st) {
  std::vector<int> values;
  std::vector<std::string> ids = sortedIds(st);
  for (size_t i = 0; i < ids.size(); ++i) {
    int index = findEx(st, ids[i]);
    values.push_back(st.exercises[index].minutes);
  }
  std::sort(values.begin(), values.end());
  if (values.empty()) {
    return 0;
  }
  size_t mid = values.size() / 2;
  if (values.size() % 2 == 1) {
    return values[mid];
  }
  return (values[mid - 1] + values[mid]) / 2;
}

static std::string topMuscle(const Store &st) {
  std::map<std::string, int> counts;
  std::vector<std::string> ids = sortedIds(st);
  for (size_t i = 0; i < ids.size(); ++i) {
    int index = findEx(st, ids[i]);
    counts[st.exercises[index].muscle] += 1;
  }
  std::string best;
  int bestCount = 0;
  for (std::map<std::string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
    if (it->second > bestCount) {
      best = it->first;
      bestCount = it->second;
    }
  }
  if (best.empty()) {
    return "-";
  }
  return best;
}

static void logTotals(const Store &st, int &totalKcal, int &dayCount) {
  totalKcal = 0;
  std::set<int> days;
  for (size_t i = 0; i < st.logs.size(); ++i) {
    const Log &log = st.logs[i];
    if (findEx(st, log.exid) < 0) {
      continue;
    }
    totalKcal += log.kcal;
    days.insert(log.day);
  }
  dayCount = static_cast<int>(days.size());
}

std::vector<std::string> cmdStats(Store &st, const std::vector<std::string> &t) {
  std::vector<std::string> out;
  if (t.size() != 1) {
    out.push_back("ERR ARG");
    return out;
  }
  std::vector<std::string> ids = sortedIds(st);
  int count = static_cast<int>(ids.size());
  int totalMinutes = 0;
  int totalIntensity = 0;
  for (size_t i = 0; i < ids.size(); ++i) {
    int index = findEx(st, ids[i]);
    totalMinutes += st.exercises[index].minutes;
    totalIntensity += st.exercises[index].intensity;
  }
  int avgIntensity = 0;
  if (count > 0) {
    avgIntensity = totalIntensity / count;
  }
  int totalKcal = 0;
  int dayCount = 0;
  logTotals(st, totalKcal, dayCount);
  out.push_back("STATS");
  out.push_back("exercises " + std::to_string(count));
  out.push_back("capacity_minutes " + std::to_string(totalMinutes));
  out.push_back("avg_intensity " + std::to_string(avgIntensity));
  out.push_back("logged_kcal " + std::to_string(totalKcal));
  out.push_back("logged_days " + std::to_string(dayCount));
  out.push_back("median_minutes " + std::to_string(medianMinutes(st)));
  out.push_back("top_muscle " + topMuscle(st));
  return out;
}

}  // namespace fb
