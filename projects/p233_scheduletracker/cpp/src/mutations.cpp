#include "app.hpp"

#include <string>
#include <vector>

std::string addTask(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 6) {
    throw CommandError("E_ARG");
  }
  std::string taskId = requireId(args[0]);
  if (!validTitle(args[1])) {
    throw CommandError("E_ARG");
  }
  if (store.has(taskId)) {
    throw CommandError("E_DUP");
  }
  long long day = checkDay(parseInteger(args[2]));
  long long start = parseInteger(args[3]);
  long long dur = parseInteger(args[4]);
  checkSpan(start, dur);
  long long prio = checkPrio(parseInteger(args[5]));
  Task task;
  task.id = taskId;
  task.title = args[1];
  task.day = day;
  task.start = start;
  task.dur = dur;
  task.prio = prio;
  task.done = false;
  store.add(task);
  history.record("del", cloneTask(task));
  return "OK ADD " + taskId;
}

static Task candidate(const Task &task, const std::string &field, const std::string &value) {
  Task edited = cloneTask(task);
  if (field == "TITLE") {
    if (!validTitle(value)) {
      throw CommandError("E_ARG");
    }
    edited.title = value;
    return edited;
  }
  if (field == "STATUS") {
    edited.done = parseStatus(value);
    return edited;
  }
  if (field == "DAY") {
    edited.day = checkDay(parseInteger(value));
  } else if (field == "START") {
    edited.start = parseInteger(value);
  } else if (field == "DUR") {
    edited.dur = parseInteger(value);
  } else if (field == "PRIO") {
    edited.prio = checkPrio(parseInteger(value));
  } else {
    throw CommandError("E_ARG");
  }
  checkSpan(edited.start, edited.dur);
  return edited;
}

std::string updateTask(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 3) {
    throw CommandError("E_ARG");
  }
  std::string taskId = requireId(args[0]);
  Task *task = store.find(taskId);
  if (task == 0) {
    throw CommandError("E_ID");
  }
  std::string field = toUpper(args[1]);
  Task edited = candidate(*task, field, args[2]);
  long long oldDay = task->day;
  long long oldStart = task->start;
  history.record("restore", cloneTask(*task));
  *task = edited;
  if (oldDay != edited.day || oldStart != edited.start) {
    store.reindex(taskId, oldDay);
  }
  return "OK UPDATE " + taskId + " " + field;
}

std::string deleteTask(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    throw CommandError("E_ARG");
  }
  std::string taskId = requireId(args[0]);
  Task *task = store.find(taskId);
  if (task == 0) {
    throw CommandError("E_ID");
  }
  history.record("restore", cloneTask(*task));
  store.remove(taskId);
  return "OK DEL " + taskId;
}
