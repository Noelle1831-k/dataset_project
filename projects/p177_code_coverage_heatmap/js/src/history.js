"use strict";

const store = require("./store");

function pushEntry(journal, kind, fileId, prev) {
  const entry = { kind: kind, id: fileId, prev: prev };
  journal.push(entry);
  if (journal.length > 4096) {
    journal.shift();
  }
}

function undo(db, journal, n) {
  let applied = 0;
  while (applied < n && journal.length > 0) {
    const entry = journal.pop();
    if (entry.kind === "ADD") {
      db.remove(entry.id);
    } else if (entry.kind === "UPD") {
      const rec = db.find(entry.id);
      if (rec !== null && entry.prev !== null) {
        rec.covered = entry.prev.covered;
      }
    } else {
      if (entry.prev !== null) {
        db.insert(store.snapshot(entry.prev));
      }
    }
    applied += 1;
  }
  return applied;
}

module.exports = { pushEntry, undo };
