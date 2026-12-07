"use strict";
function hasEntries(entries) {
  return entries.length > 0;
}
function createJournal() {
  const entries = [];
  return {
    size() { return entries.length; },
    record(kind, rid, before) { entries.push({ kind, rid, before }); },
    undo(registry, steps) {
      let undone = 0;
      while (hasEntries(entries) && undone < steps) {
        const entry = entries.pop();
        if (entry.kind === "LOG") registry.remove(entry.rid);
        else registry.replace(entry.before);
        undone += 1;
      }
      return undone;
    }
  };
}
module.exports = { createJournal };
