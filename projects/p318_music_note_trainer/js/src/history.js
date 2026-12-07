"use strict";

const { Exercise } = require("./store");

const KIND_ADD = 1;
const KIND_ANSWER = 2;
const KIND_UPDATE = 3;
const KIND_DELETE = 4;

function recordAdd(undoLog, exerciseId) {
  undoLog.push([KIND_ADD, exerciseId, 0, 0, 0, 0, 0]);
}

function recordAnswer(undoLog, item) {
  undoLog.push([KIND_ANSWER, item.id, 0, 0, 0, item.attempts, item.correct]);
}

function recordUpdate(undoLog, item) {
  undoLog.push([KIND_UPDATE, item.id, item.note, item.interval,
    item.difficulty, item.attempts, item.correct]);
}

function recordDelete(undoLog, item) {
  undoLog.push([KIND_DELETE, item.id, item.note, item.interval,
    item.difficulty, item.attempts, item.correct]);
}

function undo(store, undoLog) {
  if (undoLog.length === 0) {
    return false;
  }
  const entry = undoLog.pop();
  const kind = entry[0];
  const exerciseId = entry[1];
  if (kind === KIND_ADD) {
    store.remove(exerciseId);
  } else if (kind === KIND_ANSWER) {
    const item = store.get(exerciseId);
    if (item !== undefined) {
      item.attempts = entry[5];
      item.correct = entry[6];
    }
  } else if (kind === KIND_UPDATE) {
    const item = store.get(exerciseId);
    if (item !== undefined) {
      item.note = entry[2];
      item.interval = entry[3];
      item.difficulty = entry[4];
      item.attempts = entry[5];
      item.correct = entry[6];
    }
  } else {
    const restored = new Exercise(exerciseId, entry[2], entry[3], entry[4]);
    restored.attempts = entry[5];
    restored.correct = entry[6];
    store.add(restored);
  }
  return true;
}

module.exports = { recordAdd, recordAnswer, recordUpdate, recordDelete, undo };
