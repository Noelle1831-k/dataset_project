"use strict";

function matches(task, mode, low, high) {
  if (task.deadline < low || task.deadline > high) {
    return false;
  }
  if (mode === "open") {
    return !task.done;
  }
  if (mode === "done") {
    return task.done;
  }
  return true;
}

function selectTasks(bank, mode, low, high) {
  const selected = [];
  let index = 0;
  while (index < bank.tasks.length) {
    const task = bank.tasks[index];
    if (matches(task, mode, low, high)) {
      selected.push(task);
    }
    index += 1;
  }
  return selected;
}

function formatTask(task) {
  return `${task.id} ${task.deadline} ${task.duration} ${task.priority} ` +
    `${task.progress} ${task.status()}`;
}

function listRows(bank, mode, low, high) {
  const rows = selectTasks(bank, mode, low, high).map(formatTask);
  rows.push(`END ${rows.length}`);
  return rows;
}

module.exports = { matches, selectTasks, formatTask, listRows };
