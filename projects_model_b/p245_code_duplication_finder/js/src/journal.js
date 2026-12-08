"use strict";

const { MAX_HISTORY, makeSourceFile } = require("./domain");

function createJournal() {
  const entries = [];

  function record(kind, name, previousIds) {
    entries.push({ kind, name, prev: previousIds.slice() });
    if (entries.length > MAX_HISTORY) entries.shift();
  }

  function depth() {
    return entries.length;
  }

  function rollback(count, repo) {
    for (let step = 0; step < count; step += 1) {
      const entry = entries.pop();
      if (entry.kind === "REGISTER") {
        repo.drop(entry.name);
      } else if (entry.kind === "UPDATE") {
        repo.setTokens(entry.name, entry.prev);
      } else {
        repo.restore(makeSourceFile(entry.name, entry.prev));
      }
    }
    return entries.length;
  }

  function kinds() {
    return entries.map((entry) => entry.kind);
  }

  return { record, depth, rollback, kinds };
}

module.exports = { createJournal };
