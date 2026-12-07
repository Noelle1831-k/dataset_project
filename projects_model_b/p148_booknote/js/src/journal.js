"use strict";

const { cloneBook, cloneNote } = require("./domain");

function createJournal(capacity = 1024) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function full() {
    return entries.length >= capacity;
  }

  function record(kind, book = null, note = null) {
    entries.push({ kind, book: cloneBook(book), note: cloneNote(note) });
  }

  function replay(registry, steps) {
    for (let i = 0; i < steps; i += 1) {
      const entry = entries.pop();
      if (entry.kind === "book_add") registry.dropBook(entry.book.id);
      if (entry.kind === "note_add") registry.dropNote(entry.note.id);
      if (entry.kind === "book_update") registry.replaceBook(entry.book);
      if (entry.kind === "note_update") registry.replaceNote(entry.note);
      if (entry.kind === "book_remove") registry.addBook(entry.book);
      if (entry.kind === "note_remove") registry.addNote(entry.note);
    }
  }

  return { depth, full, record, replay };
}

module.exports = { createJournal };
