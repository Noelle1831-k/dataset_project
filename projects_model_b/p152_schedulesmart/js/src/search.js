"use strict";

const SORT_MODES = ["priority", "deadline", "duration", "id"];

function compareId(left, right) {
  if (left.taskId < right.taskId) {
    return -1;
  }
  return left.taskId > right.taskId ? 1 : 0;
}

function orderTasks(tasks, mode = "priority") {
  const ordered = tasks.slice();
  ordered.sort((left, right) => {
    if (mode === "deadline") {
      return (left.deadline - right.deadline) || compareId(left, right);
    }
    if (mode === "duration") {
      return (left.duration - right.duration) || compareId(left, right);
    }
    if (mode === "id") {
      return compareId(left, right);
    }
    return (right.priority - left.priority) || compareId(left, right);
  });
  return ordered;
}

function filterTasks(tasks, minPriority = 0, maxDeadline = 1000000, mode = "priority", limit = 1000000) {
  const selected = tasks.filter((task) => task.priority >= minPriority && task.deadline <= maxDeadline);
  return orderTasks(selected, mode).slice(0, limit);
}

function scheduleTasks(tasks, start, days, capacity) {
  const ordered = tasks.slice().sort((left, right) => {
    return (right.priority - left.priority) || (left.deadline - right.deadline) ||
      (left.duration - right.duration) || compareId(left, right);
  });
  const used = new Array(days).fill(0);
  const plans = new Array(days).fill(null).map(() => []);
  let placed = 0;
  let missed = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    const task = ordered[index];
    let found = false;
    const last = Math.min(start + days - 1, task.deadline);
    for (let day = start; day <= last; day += 1) {
      const slot = day - start;
      if (used[slot] + task.duration <= capacity) {
        used[slot] += task.duration;
        plans[slot].push(task.taskId);
        placed += 1;
        found = true;
        break;
      }
    }
    if (!found) {
      missed += 1;
    }
  }
  const lines = [];
  let total = 0;
  for (let index = 0; index < days; index += 1) {
    if (plans[index].length > 0) {
      total += used[index];
      lines.push(`PLAN day=${start + index} used=${used[index]} tasks=${plans[index].join(",")}`);
    }
  }
  const daysUsed = used.filter((amount) => amount > 0).length;
  const utilization = daysUsed > 0 ? Math.floor(total * 10000 / (daysUsed * capacity)) : 0;
  lines.push(`SUMMARY scheduled=${placed} unscheduled=${missed} days_used=${daysUsed} utilization=${utilization}`);
  return lines;
}

module.exports = { SORT_MODES, orderTasks, filterTasks, scheduleTasks };
