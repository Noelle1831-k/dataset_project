"use strict";

const { cloneBook } = require("./domain");
const MAX_ENTRIES = 256;

function createJournal() {
  const entries = [];
  return {
    size() {
      return entries.length;
    },
    record(kind, book, bookId) {
      const snapshot = book === null ? null : cloneBook(book);
      entries.push({ kind, book: snapshot, bookId });
      if (entries.length > MAX_ENTRIES) entries.shift();
    },
    rollback(registry, count) {
      let restored = 0;
      while (restored < count && entries.length > 0) {
        const entry = entries.pop();
        if (entry.kind === "REGISTER") {
          registry.remove(entry.bookId);
        } else {
          registry.restore(entry.book);
        }
        restored += 1;
      }
      return restored;
    }
  };
}

module.exports = { MAX_ENTRIES, createJournal };
