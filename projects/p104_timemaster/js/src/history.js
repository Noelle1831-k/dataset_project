"use strict";

const store = require("./store");

function record(db, entry) {
  db.history.push(entry);
  while (db.history.length > store.MAX_HISTORY) {
    db.history.shift();
  }
}

function historySize(db) {
  return db.history.length;
}

function projectedCount(db, count) {
  let total = store.taskCount(db);
  let index = db.history.length - 1;
  let steps = 0;
  while (steps < count && index >= 0) {
    const kind = db.history[index].kind;
    if (kind === "ADD") {
      total -= 1;
    } else if (kind === "DEL") {
      total += 1;
    }
    if (total > store.MAX_TASKS) {
      return -1;
    }
    index -= 1;
    steps += 1;
  }
  return total;
}

function applyInverse(db, entry) {
  if (entry.kind === "ADD") {
    store.deleteTask(db, entry.id);
    return;
  }
  if (entry.kind === "UPDATE") {
    const task = store.getTask(db, entry.id);
    if (task === undefined) {
      return;
    }
    task.priority = entry.prev.priority;
    task.duration = entry.prev.duration;
    task.slot = entry.prev.slot;
    return;
  }
  if (entry.kind === "DEL") {
    const restored = { id: entry.prev.id, name: entry.prev.name, priority: entry.prev.priority, duration: entry.prev.duration, slot: entry.prev.slot };
    store.insertTask(db, restored);
  }
}

function undo(db, count) {
  if (count < 1 || count > historySize(db)) {
    return { problem: "RANGE", done: 0 };
  }
  if (projectedCount(db, count) < 0) {
    return { problem: "FULL", done: 0 };
  }
  let done = 0;
  while (done < count) {
    const entry = db.history.pop();
    applyInverse(db, entry);
    done += 1;
  }
  return { problem: null, done: done };
}

module.exports = { record, historySize, projectedCount, applyInverse, undo };
