"use strict";

function planOrder(tasks) {
  return tasks.slice().sort((a, b) => {
    if (a.pri !== b.pri) {
      return b.pri - a.pri;
    }
    if (a.dur !== b.dur) {
      return a.dur - b.dur;
    }
    if (a.start !== b.start) {
      return a.start - b.start;
    }
    if (a.tid < b.tid) {
      return -1;
    }
    if (a.tid > b.tid) {
      return 1;
    }
    return 0;
  });
}

function selectForPlan(registry, day, limit) {
  const eligible = registry.dayTasks(day).filter((task) => task.state !== "skipped");
  return planOrder(eligible).slice(0, limit);
}

function packSlots(tasks) {
  if (tasks.length === 0) {
    return { slots: [], total: 0, finish: 0, score: 0 };
  }
  let base = tasks[0].start;
  for (const task of tasks) {
    if (task.start < base) {
      base = task.start;
    }
  }
  let cursor = base;
  let priTotal = 0;
  const slots = [];
  for (const task of tasks) {
    slots.push({ task: task, at: cursor });
    cursor += task.dur;
    priTotal += task.pri;
  }
  const total = cursor - base;
  const score = Math.floor((priTotal * 100) / tasks.length);
  return { slots, total, finish: cursor, score };
}

function taskScore(task) {
  if (task.state === "done") {
    return task.pri * 100 + Math.floor(task.dur / 10);
  }
  if (task.state === "pending") {
    return task.pri * 10;
  }
  return 0;
}

function leaderboardRows(registry, limit, dayFilter) {
  const rows = [];
  for (const day of registry.days()) {
    if (dayFilter !== null && day !== dayFilter) {
      continue;
    }
    const tasks = registry.dayTasks(day);
    let score = 0;
    let done = 0;
    for (const task of tasks) {
      score += taskScore(task);
      if (task.state === "done") {
        done += 1;
      }
    }
    rows.push({ day: day, score: score, done: done, total: tasks.length });
  }
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    return a.day - b.day;
  });
  return rows.slice(0, limit);
}

function renderPlan(day, slots, total, finish, score) {
  const lines = [`OK PLAN day=${day} count=${slots.length} total=${total} finish=${finish} score=${score}`];
  slots.forEach((slot, index) => {
    const task = slot.task;
    lines.push(`SLOT ${index + 1} ${task.tid} at=${slot.at} dur=${task.dur} pri=${task.pri}`);
  });
  return lines;
}

function renderLeaderboard(rows) {
  const lines = [`OK LEADERBOARD count=${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(`RANK ${index + 1} day=${row.day} score=${row.score} done=${row.done} total=${row.total}`);
  });
  return lines;
}

module.exports = {
  planOrder, selectForPlan, packSlots, taskScore, leaderboardRows,
  renderPlan, renderLeaderboard,
};
