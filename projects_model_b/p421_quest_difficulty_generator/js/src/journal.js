"use strict";
// Reversible action history for repository mutations.
const { cloneQuest } = require("./domain");

function createJournal() {
  const entries = [];

  function revision() {
    return entries.length;
  }

  function recordAdd(qid) {
    entries.push({ kind: "ADD", qid, prior: null });
  }

  function recordDelete(quest) {
    entries.push({ kind: "DELETE", qid: quest.qid, prior: cloneQuest(quest) });
  }

  function recordModify(quest) {
    entries.push({ kind: "MODIFY", qid: quest.qid, prior: cloneQuest(quest) });
  }

  function rollback(steps, registry) {
    const restored = Math.min(steps, entries.length);
    let remaining = restored;
    while (remaining > 0) {
      const entry = entries.pop();
      if (entry.kind === "ADD") {
        registry.remove(entry.qid);
      } else if (entry.kind === "DELETE") {
        registry.add(cloneQuest(entry.prior));
      } else {
        registry.replace(cloneQuest(entry.prior));
      }
      remaining -= 1;
    }
    return restored;
  }

  return { revision, recordAdd, recordDelete, recordModify, rollback };
}

module.exports = { createJournal };
