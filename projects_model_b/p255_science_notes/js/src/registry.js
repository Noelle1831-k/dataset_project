"use strict";

const { cloneNote } = require("./domain");

function createRegistry() {
  const books = new Map();
  const notes = new Map();

  function snapshot() {
    const savedBooks = new Map();
    const savedNotes = new Map();
    books.forEach((book, key) => savedBooks.set(key, Object.assign({}, book)));
    notes.forEach((note, key) => savedNotes.set(key, cloneNote(note)));
    return { books: savedBooks, notes: savedNotes };
  }

  function restore(state) {
    books.clear();
    notes.clear();
    state.books.forEach((book, key) => books.set(key, Object.assign({}, book)));
    state.notes.forEach((note, key) => notes.set(key, cloneNote(note)));
  }

  return {
    books,
    notes,
    snapshot,
    restore,
    addBook(book) { books.set(book.book, book); },
    findBook(key) { return books.get(key); },
    addNote(note) { notes.set(note.nid, note); },
    findNote(nid) { return notes.get(nid); },
    removeNote(nid) { notes.delete(nid); },
    bookCount() { return books.size; },
    noteCount() { return notes.size; },
  };
}

module.exports = { createRegistry };
