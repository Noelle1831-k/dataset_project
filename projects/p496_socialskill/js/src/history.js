"use strict";

const MAX_UNDO = 256;

function record(stack, kind, payload) {
  stack.push({ kind: kind, payload: payload });
  if (stack.length > MAX_UNDO) {
    stack.shift();
  }
  return stack.length;
}

function revertLog(state) {
  const rec = state.dropLastLog();
  if (rec === null) {
    return false;
  }
  const user = state.findUser(rec.uid);
  if (user === null) {
    return true;
  }
  user.attempts -= 1;
  user.points -= rec.awarded;
  user.scoreSum -= rec.score;
  const slot = user.skills[rec.skill];
  slot.attempts -= 1;
  slot.points -= rec.awarded;
  slot.scoreSum -= rec.score;
  user.best = state.recomputeBest(rec.uid);
  return true;
}

function undoLast(state, stack) {
  if (stack.length === 0) {
    return null;
  }
  const entry = stack.pop();
  const kind = entry.kind;
  if (kind === "USER") {
    state.dropLastUser();
  } else if (kind === "EXERCISE") {
    state.dropLastExercise();
  } else if (kind === "LOG") {
    revertLog(state);
  } else if (kind === "GOAL") {
    const user = state.findUser(entry.payload.uid);
    if (user !== null) {
      user.goal = entry.payload.prev;
    }
  }
  return kind;
}

module.exports = { MAX_UNDO, record, revertLog, undoLast };
