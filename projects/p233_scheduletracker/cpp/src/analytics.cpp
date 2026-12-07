#include "app.hpp"

#include <algorithm>

long long medianOf(std::vector<long long> values) {
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  std::size_t size = values.size();
  if (size % 2 == 1) {
    return values[size / 2];
  }
  return (values[size / 2 - 1] + values[size / 2]) / 2;
}

long long busiestDay(Store &store) {
  long long bestDay = -1;
  long long bestValue = -1;
  long long day = 0;
  while (day <= MAX_DAY) {
    std::vector<Task> tasks = store.dayTasks(day);
    if (!tasks.empty()) {
      long long openDur = 0;
      for (std::size_t i = 0; i < tasks.size(); ++i) {
        if (!tasks[i].done) {
          openDur += tasks[i].dur;
        }
      }
      if (openDur > bestValue) {
        bestValue = openDur;
        bestDay = day;
      }
    }
    day += 1;
  }
  return bestDay;
}

std::vector<std::string> stats(Store &store) {
  long long count = store.size();
  long long done = 0;
  long long totalDur = 0;
  long long openDur = 0;
  std::vector<long long> durs;
  std::vector<long long> days(static_cast<std::size_t>(MAX_DAY + 1), 0);
  std::vector<Task> tasks = store.allTasks();
  for (std::size_t i = 0; i < tasks.size(); ++i) {
    totalDur += tasks[i].dur;
    durs.push_back(tasks[i].dur);
    days[static_cast<std::size_t>(tasks[i].day)] += 1;
    if (tasks[i].done) {
      done += 1;
    } else {
      openDur += tasks[i].dur;
    }
  }
  long long usedDays = 0;
  for (std::size_t i = 0; i < days.size(); ++i) {
    if (days[i] > 0) {
      usedDays += 1;
    }
  }
  long long mean = 0;
  if (count > 0) {
    mean = totalDur / count;
  }
  std::vector<std::string> lines;
  lines.push_back("S count " + std::to_string(count));
  lines.push_back("S done " + std::to_string(done));
  lines.push_back("S open " + std::to_string(count - done));
  lines.push_back("S totalDur " + std::to_string(totalDur));
  lines.push_back("S openDur " + std::to_string(openDur));
  lines.push_back("S meanDur " + std::to_string(mean));
  lines.push_back("S medianDur " + std::to_string(medianOf(durs)));
  lines.push_back("S days " + std::to_string(usedDays));
  lines.push_back("S busiest " + std::to_string(busiestDay(store)));
  return lines;
}
