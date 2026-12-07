"use strict";

const { copyEntity } = require("./domain");

function createJournal(limit = 1024) {
  const entries = [];

  function push(entry) {
    if (entries.length >= limit) {
      throw new Error("journal full");
    }
    entries.push(entry);
  }

  function recordAdd(entity) {
    push({ action: "add", after: copyEntity(entity) });
  }

  function recordUpdate(before, after) {
    push({ action: "update", before: copyEntity(before), after: copyEntity(after) });
  }

  function recordRemove(entity) {
    push({ action: "remove", before: copyEntity(entity) });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let done = 0;
    while (done < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.action === "add") {
        registry.remove(entry.after.ident);
      } else if (entry.action === "remove") {
        registry.add(entry.before);
      } else {
        registry.replace(entry.before);
      }
      done += 1;
    }
    return done;
  }

  return { recordAdd, recordUpdate, recordRemove, size, rollback };
}

module.exports = { createJournal };
