"use strict";

const { overlaps, taskSlack } = require("./domain");

function filterTasks(tasks, spec) {
  const matched = tasks.filter((task) => {
    if ("category" in spec && task.category !== spec.category) return false;
    if ("status" in spec && task.status !== spec.status) return false;
    if ("priority" in spec && task.priority !== spec.priority) return false;
    if ("priority_min" in spec && task.priority < spec.priority_min) return false;
    if ("priority_max" in spec && task.priority > spec.priority_max) return false;
    if ("window" in spec && !overlaps(task.window_start, task.window_end,
      spec.window[0], spec.window[1])) return false;
    if ("min_slack" in spec && taskSlack(task) < spec.min_slack) return false;
    return true;
  });
  matched.sort((a, b) => {
    if (a.slot_start < 0 || b.slot_start < 0) {
      if (a.slot_start < 0 && b.slot_start >= 0) return 1;
      if (b.slot_start < 0 && a.slot_start >= 0) return -1;
    }
    const aStart = a.slot_start >= 0 ? a.slot_start : 0;
    const bStart = b.slot_start >= 0 ? b.slot_start : 0;
    return (aStart - bStart) || (b.priority - a.priority) ||
      (b.duration - a.duration) || (a.id - b.id);
  });
  return matched;
}

function leaderboard(tasks, metric, count, category = null, status = null) {
  const selected = tasks.filter((task) =>
    (category === null || task.category === category) &&
    (status === null || task.status === status));
  selected.sort((a, b) => {
    if (metric === "priority") {
      return (b.priority - a.priority) || (b.duration - a.duration) ||
        (taskSlack(a) - taskSlack(b)) || (a.id - b.id);
    }
    if (metric === "duration") {
      return (b.duration - a.duration) || (b.priority - a.priority) || (a.id - b.id);
    }
    if (metric === "start") {
      return (Number(a.slot_start < 0) - Number(b.slot_start < 0)) ||
        ((a.slot_start >= 0 ? a.slot_start : 0) - (b.slot_start >= 0 ? b.slot_start : 0)) ||
        (b.priority - a.priority) || (a.id - b.id);
    }
    return (taskSlack(a) - taskSlack(b)) || (b.priority - a.priority) || (a.id - b.id);
  });
  return selected.slice(0, count);
}

function metricValue(task, metric) {
  if (metric === "priority") return task.priority;
  if (metric === "duration") return task.duration;
  if (metric === "start") return task.slot_start;
  return taskSlack(task);
}

module.exports = { filterTasks, leaderboard, metricValue };
