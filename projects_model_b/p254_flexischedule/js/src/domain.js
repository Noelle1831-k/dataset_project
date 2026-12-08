"use strict";

const CATEGORIES = new Set(["WORK", "LEARN", "HEALTH", "PERSONAL"]);
const STATUSES = new Set(["ACTIVE", "DONE"]);
const DAY_MINUTES = 1440;

function createTask(fields) {
  return { id: fields.id, title: fields.title, priority: fields.priority,
    duration: fields.duration, window_start: fields.window_start,
    window_end: fields.window_end, category: fields.category,
    status: fields.status || "ACTIVE", slot_start: fields.slot_start ?? -1 };
}

function cloneTask(task) {
  return createTask(task);
}

function slotEnd(task) {
  return task.slot_start < 0 ? -1 : task.slot_start + task.duration;
}

function taskSlack(task) {
  return task.window_end - task.window_start - task.duration;
}

function occupies(task) {
  return task.status === "ACTIVE" && task.slot_start >= 0;
}

function overlaps(startA, endA, startB, endB) {
  return startA < endB && startB < endA;
}

function validateTask(task) {
  if (!CATEGORIES.has(task.category) || !STATUSES.has(task.status)) {
    throw new Error("E_VALUE");
  }
  if (task.duration > task.window_end - task.window_start) throw new Error("E_VALUE");
  return task;
}

function toPlain(task) {
  return { id: task.id, title: task.title, priority: task.priority,
    duration: task.duration, window_start: task.window_start,
    window_end: task.window_end, category: task.category,
    status: task.status, slot_start: task.slot_start };
}

module.exports = { CATEGORIES, STATUSES, DAY_MINUTES, createTask, cloneTask, slotEnd,
  taskSlack, occupies, overlaps, validateTask, toPlain };
