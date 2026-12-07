"use strict";

const store = require("./store");

function recordCount(session) {
  return session.history.length;
}

function undo(session) {
  const stack = session.history;
  if (stack.length === 0) {
    return null;
  }
  const record = stack.pop();
  session.score = record.score;
  session.combo = record.combo;
  session.maxCombo = record.maxCombo;
  session.fuel = record.fuel;
  session.drifts = record.drifts;
  session.cornerIndex = record.cornerIndex;
  session.gripBp = record.gripBp;
  session.powerBp = record.powerBp;
  session.weightBp = record.weightBp;
  return record;
}

function replay(session, records) {
  let restored = 0;
  while (records.length > 0) {
    store.pushHistory(session, records.shift());
    restored += 1;
  }
  return restored;
}

module.exports = { recordCount, undo, replay };
