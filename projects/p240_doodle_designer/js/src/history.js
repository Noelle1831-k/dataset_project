"use strict";

const store = require("./store");

function remember(doodle) {
  const snapshot = doodle.snapshot();
  if (doodle.history.length >= store.MAX_HISTORY) {
    doodle.history.shift();
    doodle.history.push(snapshot);
    return;
  }
  doodle.history.push(snapshot);
}

function undo(doodle) {
  const count = doodle.history.length;
  if (count === 0) {
    return "EMPTY_HISTORY";
  }
  const snapshot = doodle.history.pop();
  doodle.restore(snapshot);
  return null;
}

function depth(doodle) {
  let total = 0;
  for (const item of doodle.history) {
    if (item !== undefined && item !== null) {
      total += 1;
    }
  }
  return total;
}

module.exports = { remember, undo, depth };
