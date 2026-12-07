#include "app.hpp"

std::string formatTask(const Task &task) {
  std::string status = task.done ? "DONE" : "OPEN";
  return "T " + task.id + " " + task.title + " " + std::to_string(task.start) + " "
         + std::to_string(task.dur) + " " + std::to_string(task.prio) + " " + status;
}

std::vector<std::string> queryDay(Store &store, const std::vector<std::string> &args) {
  if (args.size() < 1 || args.size() > 2) {
    throw CommandError("E_ARG");
  }
  long long day = checkDay(parseInteger(args[0]));
  long long threshold = 1;
  if (args.size() == 2) {
    threshold = checkPrio(parseInteger(args[1]));
  }
  std::vector<std::string> rows;
  long long total = 0;
  std::vector<Task> tasks = store.dayTasks(day);
  for (std::size_t i = 0; i < tasks.size(); ++i) {
    if (tasks[i].prio < threshold) {
      continue;
    }
    rows.push_back(formatTask(tasks[i]));
    total += 1;
  }
  rows.push_back("N " + std::to_string(total));
  return rows;
}
