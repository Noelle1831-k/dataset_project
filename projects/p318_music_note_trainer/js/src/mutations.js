"use strict";

const { Exercise } = require("./store");
const history = require("./history");
const query = require("./query");

function addExercise(store, undoLog, exerciseId, note, interval, difficulty) {
  const item = new Exercise(exerciseId, note, interval, difficulty);
  if (!store.add(item)) {
    return "ERR DUP_ID";
  }
  history.recordAdd(undoLog, exerciseId);
  return `OK ADD ${exerciseId}`;
}

function answerExercise(store, undoLog, exerciseId, pitch) {
  const item = store.get(exerciseId);
  if (item === undefined) {
    return "ERR MISSING";
  }
  history.recordAnswer(undoLog, item);
  item.attempts += 1;
  const correct = query.isCorrectAnswer(item, pitch);
  if (correct) {
    item.correct += 1;
  }
  const status = correct ? "CORRECT" : "WRONG";
  return `OK ANSWER ${exerciseId} ${status} ${item.attempts} ${item.correct}`;
}

function updateExercise(store, undoLog, exerciseId, note, interval, difficulty) {
  const item = store.get(exerciseId);
  if (item === undefined) {
    return "ERR MISSING";
  }
  history.recordUpdate(undoLog, item);
  item.note = note;
  item.interval = interval;
  item.difficulty = difficulty;
  return `OK UPDATE ${exerciseId}`;
}

function deleteExercise(store, undoLog, exerciseId) {
  const item = store.get(exerciseId);
  if (item === undefined) {
    return "ERR MISSING";
  }
  history.recordDelete(undoLog, item);
  store.remove(exerciseId);
  return `OK DELETE ${exerciseId}`;
}

module.exports = { addExercise, answerExercise, updateExercise, deleteExercise };
