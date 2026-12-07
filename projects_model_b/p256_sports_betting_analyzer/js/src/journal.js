"use strict";
const { TokenError } = require("./lexer");
const { cloneMatch } = require("./domain");
const MAX_HISTORY = 32;

function createJournal() {
  const snapshots = [];

  function depth() { return snapshots.length; }
  function capture(snapshot) {
    if (snapshots.length === MAX_HISTORY) snapshots.shift();
    snapshots.push(snapshot.map(cloneMatch));
  }
  function rewind(steps) {
    if (snapshots.length === 0) throw new TokenError("EMPTY");
    const actual = Math.min(steps, snapshots.length);
    let state = null;
    for (let count = 0; count < actual; count += 1) {
      state = snapshots.pop();
    }
    return { state, actual };
  }
  return { depth, capture, rewind };
}

module.exports = { createJournal, MAX_HISTORY };
