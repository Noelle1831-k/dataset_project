"use strict";

function createJournal() {
  const entries = [];
  return {
    recordRegister(ident) {
      entries.push({ kind: "register", ident: ident, project: null });
    },
    recordSnapshot(kind, project) {
      entries.push({ kind: kind, ident: project.ident, project: project });
    },
    pop() {
      return entries.pop();
    },
    remaining() {
      return entries.length;
    },
    isEmpty() {
      return entries.length === 0;
    },
  };
}

module.exports = { createJournal };
