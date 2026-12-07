"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  const journal = {
    entries: [],

    record(snapshot) {
      journal.entries.push(snapshot);
    },

    depth() {
      return journal.entries.length;
    },

    peek() {
      if (journal.entries.length === 0) {
        return undefined;
      }
      return journal.entries[journal.entries.length - 1];
    },

    revisions() {
      return journal.entries.map((entry) => entry.rev);
    },

    rollback(count) {
      if (journal.entries.length === 0) {
        throw new LexError("EMPTY");
      }
      if (count < 1) {
        throw new LexError("BAD_ARG");
      }
      const take = count < journal.entries.length ? count : journal.entries.length;
      const base = journal.entries[journal.entries.length - take];
      journal.entries.splice(journal.entries.length - take, take);
      return { base, undone: take };
    },

    reset() {
      journal.entries = [];
    },
  };
  return journal;
}

module.exports = { createJournal };
