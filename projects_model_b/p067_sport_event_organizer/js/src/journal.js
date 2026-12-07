"use strict";

const { MAX_JOURNAL } = require("./domain");

function createJournal(limit = MAX_JOURNAL) {
  const entries = [];

  function push(snapshot) {
    entries.push(snapshot);
    if (entries.length > limit) {
      entries.shift();
    }
  }

  function depth() {
    return entries.length;
  }

  function rollback(count) {
    const actual = Math.min(count, entries.length);
    let target = null;
    for (let step = 0; step < actual; step += 1) {
      target = entries.pop();
    }
    return { actual, snapshot: target };
  }

  return { push, depth, rollback };
}

module.exports = { createJournal };
