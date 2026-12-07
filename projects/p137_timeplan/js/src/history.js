"use strict";

const { Task } = require("./store");

function record(bank, kind, task) {
  bank.pushAction(kind, task);
}

function restore(bank, snapshot) {
  const task = new Task(snapshot[0], snapshot[1], snapshot[2], snapshot[3]);
  task.progress = snapshot[4];
  task.done = snapshot[5];
  return bank.restore(task);
}

function undo(bank, count) {
  if (count < 1 || count > bank.actions.length) {
    return false;
  }
  let remaining = count;
  while (remaining > 0) {
    const action = bank.popAction();
    if (action === null) {
      return false;
    }
    const snapshot = action.snapshot;
    if (action.kind === "ADD") {
      const index = bank.find(snapshot[0]);
      if (index >= 0) {
        bank.eraseAt(index);
      }
    } else {
      restore(bank, snapshot);
    }
    remaining -= 1;
  }
  return true;
}

module.exports = { record, undo, restore };
