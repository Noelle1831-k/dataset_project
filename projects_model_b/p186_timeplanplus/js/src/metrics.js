"use strict";

const domain = require("./domain");

function summarize(registry) {
  const tasks = registry.taskList();
  let estimates = 0;
  let completed = 0;
  for (const task of tasks) {
    estimates += task.estimate;
    completed += task.done < task.estimate ? task.done : task.estimate;
  }
  const progressBp = estimates === 0 ? 0 : Math.floor((completed * 10000) / estimates);
  const priorities = tasks.map((task) => task.priority).sort((left, right) => left - right);
  const meanX100 = tasks.length === 0 ? 0 : Math.floor((priorities.reduce((sum, value) => sum + value, 0) * 100) / tasks.length);
  const median = priorities.length === 0 ? 0 : priorities[Math.floor((priorities.length - 1) / 2)];
  const open = tasks.filter((task) => domain.taskStatus(task) === domain.OPEN).length;
  const done = tasks.filter((task) => domain.taskStatus(task) === domain.DONE).length;
  const habits = registry.habitList();
  let checks = 0;
  let bestStreak = 0;
  for (const habit of habits) {
    checks += habit.checks;
    if (habit.best > bestStreak) {
      bestStreak = habit.best;
    }
  }
  const slots = registry.slotList();
  let slotMinutes = 0;
  for (const slot of slots) {
    slotMinutes += slot.minutes;
  }
  return {
    tasks: tasks.length,
    open: open,
    done: done,
    progress_bp: progressBp,
    priority_mean_x100: meanX100,
    priority_median: median,
    habits: habits.length,
    checks: checks,
    best_streak: bestStreak,
    slots: slots.length,
    slot_minutes: slotMinutes
  };
}

function report(registry) {
  const values = summarize(registry);
  const order = ["tasks", "open", "done", "progress_bp", "priority_mean_x100",
    "priority_median", "habits", "checks", "best_streak", "slots", "slot_minutes"];
  const sections = [];
  for (const key of order) {
    sections.push(key + "=" + values[key]);
  }
  return ["REPORT " + sections.join(" ")];
}

module.exports = { summarize, report };
