// Aggregate productivity statistics with integer-only reductions.
"use strict";

const store = require("./store");

function median_duration(tasks) {
  if (tasks.length === 0) {
    return 0;
  }
  const values = [];
  for (const task of tasks) {
    values.push(task.duration);
  }
  values.sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  const total = values[middle - 1] + values[middle];
  return Math.floor(total / 2);
}

function compute_stats(db) {
  const tasks = store.ordered_tasks(db);
  let todo = 0;
  let done = 0;
  let durationSum = 0;
  let prioritySum = 0;
  let deadlineMin = -1;
  for (const task of tasks) {
    if (task.status === "TODO") {
      todo += 1;
    } else {
      done += 1;
    }
    durationSum += task.duration;
    prioritySum += task.priority;
    if (deadlineMin < 0 || task.deadline < deadlineMin) {
      deadlineMin = task.deadline;
    }
  }
  const total = tasks.length;
  let average = 0;
  if (total > 0) {
    average = Math.floor(prioritySum / total);
  }
  return {
    total: total,
    todo: todo,
    done: done,
    duration_sum: durationSum,
    avg_priority: average,
    median_duration: median_duration(tasks),
    min_deadline: deadlineMin,
  };
}

function handle_stats(db) {
  const stats = compute_stats(db);
  const fields = [
    "STATS",
    String(stats.total),
    String(stats.todo),
    String(stats.done),
    String(stats.duration_sum),
    String(stats.avg_priority),
    String(stats.median_duration),
    String(stats.min_deadline),
  ];
  return [fields.join(" ")];
}

module.exports = {
  median_duration: median_duration,
  compute_stats: compute_stats,
  handle_stats: handle_stats,
};
