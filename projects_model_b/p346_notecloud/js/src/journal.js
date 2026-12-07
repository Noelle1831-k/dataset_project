"use strict";

const { ProtocolError } = require("./lexer");

function createJournal() {
  const entries = [];
  let applied = 0;

  return {
    depth() {
      return entries.length;
    },
    appliedCount() {
      return applied;
    },
    record(entry) {
      entries.push(entry);
      applied += 1;
    },
    undo(reg, steps) {
      if (steps < 1 || steps > entries.length) {
        throw new ProtocolError("RANGE");
      }
      let done = 0;
      while (done < steps) {
        const entry = entries.pop();
        if (entry.kind === "add_nb") {
          reg.dropNotebook(entry.nb);
        } else if (entry.kind === "add_note") {
          reg.deleteNote(entry.note);
        } else if (entry.kind === "upd_note") {
          reg.restoreNote(entry.before);
        } else if (entry.kind === "rm_note") {
          reg.restoreNote(entry.note);
        }
        done += 1;
      }
      return done;
    },
    describe(limit) {
      const size = limit === undefined ? 3 : limit;
      const tail = size > 0 ? entries.slice(-size) : [];
      return tail
        .slice()
        .reverse()
        .map((entry) => `J ${entry.kind} ${entry.seq}`);
    },
  };
}

module.exports = { createJournal };
