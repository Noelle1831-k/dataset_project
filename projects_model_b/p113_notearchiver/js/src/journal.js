"use strict";

const domain = require("./domain");

function createJournal() {
  const records = [];

  function record(before, after) {
    records.push({
      before: before === null ? null : domain.cloneNote(before),
      nid: after.nid,
    });
  }

  function size() {
    return records.length;
  }

  function undo(count, registry) {
    let undone = 0;
    while (undone < count && records.length > 0) {
      const entry = records.pop();
      if (entry.before === null) {
        registry.drop(entry.nid);
      } else {
        registry.put(entry.before);
      }
      undone += 1;
    }
    return undone;
  }

  return { record, size, undo };
}

module.exports = { createJournal };
