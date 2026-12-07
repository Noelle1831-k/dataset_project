"use strict";

const { copyEntry } = require("./domain");

function createJournal() {
  const records = [];
  return {
    noteRegister(entry) {
      records.push({ kind: "register", saved: copyEntry(entry) });
    },
    noteUpdate(before) {
      records.push({ kind: "update", saved: copyEntry(before) });
    },
    noteRemove(before) {
      records.push({ kind: "remove", saved: copyEntry(before) });
    },
    size() {
      return records.length;
    },
    rollback(registry, steps) {
      let applied = 0;
      while (applied < steps && records.length > 0) {
        const record = records.pop();
        if (record.kind === "register") {
          registry.drop(record.saved.ident);
        } else if (record.kind === "update") {
          registry.replace(copyEntry(record.saved));
        } else {
          registry.restore(record.saved);
        }
        applied += 1;
      }
      return applied;
    },
  };
}

module.exports = { createJournal };
