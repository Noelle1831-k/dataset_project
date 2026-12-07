"use strict";

const { parseInteger } = require("./parser");

function compareRank(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.progress !== b.progress) {
    return a.progress - b.progress;
  }
  if (a.deadline !== b.deadline) {
    return a.deadline - b.deadline;
  }
  if (a.duration !== b.duration) {
    return a.duration - b.duration;
  }
  if (a.taskId < b.taskId) {
    return -1;
  }
  if (a.taskId > b.taskId) {
    return 1;
  }
  return 0;
}

function rankedTasks(store) {
  const candidates = [];
  for (const task of store.ordered()) {
    if (task.progress < 100) {
      candidates.push(task);
    }
  }
  candidates.sort(compareRank);
  return candidates;
}

function rankCommand(store, parts) {
  if (parts.length !== 2) {
    return "ERR ARGS";
  }
  let limit;
  try {
    limit = parseInteger(parts[1]);
  } catch (error) {
    return "ERR NUM";
  }
  if (limit < 1 || limit > 100) {
    return "ERR DOMAIN";
  }
  const candidates = rankedTasks(store);
  const shown = candidates.slice(0, limit);
  const lines = ["RANK " + shown.length];
  let position = 1;
  for (const task of shown) {
    lines.push("RANKED " + position + " " + task.taskId + " " +
      task.priority + " " + task.progress + " " + task.deadline + " " +
      task.status());
    position += 1;
  }
  return lines.join("\n");
}

function scheduleCommand(store, parts) {
  if (parts.length !== 2) {
    return "ERR ARGS";
  }
  let capacity;
  try {
    capacity = parseInteger(parts[1]);
  } catch (error) {
    return "ERR NUM";
  }
  if (capacity < 1 || capacity > 100000) {
    return "ERR DOMAIN";
  }
  let used = 0;
  let late = 0;
  const slots = [];
  for (const task of rankedTasks(store)) {
    if (used + task.duration > capacity) {
      continue;
    }
    const start = used;
    const end = start + task.duration;
    if (end > task.deadline) {
      late += 1;
    }
    slots.push({ task, start, end });
    used = end;
  }
  const lines = ["SCHEDULE " + slots.length + " " + used + " " + late];
  let position = 1;
  for (const slot of slots) {
    lines.push("SLOT " + position + " " + slot.task.taskId + " " +
      slot.start + " " + slot.end + " " + slot.task.deadline);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { rankedTasks, rankCommand, scheduleCommand };
