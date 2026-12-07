#include "app.hpp"

#include <algorithm>

long long scoreOf(const Task &task) {
  return task.prio * 10 + task.dur / 30;
}

std::vector<std::string> rankTop(Store &store, const std::vector<std::string> &args) {
  if (args.size() < 1 || args.size() > 2) {
    throw CommandError("E_ARG");
  }
  long long limit = parseInteger(args[0]);
  if (limit < 0) {
    throw CommandError("E_DOMAIN");
  }
  long long day = -1;
  if (args.size() == 2) {
    day = checkDay(parseInteger(args[1]));
  }
  std::vector<Task> pool;
  std::vector<std::string> ids = store.ids();
  for (std::size_t i = 0; i < ids.size(); ++i) {
    Task *task = store.find(ids[i]);
    if (task == 0) {
      continue;
    }
    if (day >= 0 && task->day != day) {
      continue;
    }
    pool.push_back(*task);
  }
  std::sort(pool.begin(), pool.end(), [](const Task &a, const Task &b) {
    long long sa = scoreOf(a);
    long long sb = scoreOf(b);
    if (sa != sb) {
      return sa > sb;
    }
    if (a.dur != b.dur) {
      return a.dur > b.dur;
    }
    return a.id < b.id;
  });
  std::vector<std::string> lines;
  long long emitted = 0;
  long long position = 1;
  while (emitted < limit && emitted < static_cast<long long>(pool.size())) {
    const Task &task = pool[static_cast<std::size_t>(emitted)];
    lines.push_back("K " + std::to_string(position) + " " + task.id + " "
                    + std::to_string(scoreOf(task)));
    position += 1;
    emitted += 1;
  }
  lines.push_back("N " + std::to_string(emitted));
  return lines;
}

std::vector<std::string> planDay(Store &store, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    throw CommandError("E_ARG");
  }
  long long day = checkDay(parseInteger(args[0]));
  std::vector<Task> candidates;
  std::vector<Task> tasks = store.dayTasks(day);
  for (std::size_t i = 0; i < tasks.size(); ++i) {
    if (tasks[i].done) {
      continue;
    }
    candidates.push_back(tasks[i]);
  }
  std::sort(candidates.begin(), candidates.end(), [](const Task &a, const Task &b) {
    long long ea = taskEnd(a);
    long long eb = taskEnd(b);
    if (ea != eb) {
      return ea < eb;
    }
    if (a.start != b.start) {
      return a.start < b.start;
    }
    return a.id < b.id;
  });
  std::vector<Task> chosen;
  long long lastEnd = -1;
  for (std::size_t i = 0; i < candidates.size(); ++i) {
    if (candidates[i].start < lastEnd) {
      continue;
    }
    chosen.push_back(candidates[i]);
    lastEnd = taskEnd(candidates[i]);
  }
  std::sort(chosen.begin(), chosen.end(), [](const Task &a, const Task &b) {
    if (a.start != b.start) {
      return a.start < b.start;
    }
    return a.id < b.id;
  });
  std::vector<std::string> lines;
  long long total = 0;
  for (std::size_t i = 0; i < chosen.size(); ++i) {
    lines.push_back("G " + chosen[i].id + " " + std::to_string(chosen[i].start) + " "
                    + std::to_string(taskEnd(chosen[i])));
    total += chosen[i].dur;
  }
  lines.push_back("P " + std::to_string(static_cast<long long>(chosen.size())) + " "
                  + std::to_string(total));
  return lines;
}
