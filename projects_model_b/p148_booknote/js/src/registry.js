"use strict";

const { cloneBook, cloneNote } = require("./domain");

function createRegistry() {
  const books = [];
  const notes = [];
  let mutations = 0;

  function findBook(bookId) {
    for (const book of books) {
      if (book.id === bookId) return book;
    }
    return null;
  }

  function findNote(noteId) {
    for (const note of notes) {
      if (note.id === noteId) return note;
    }
    return null;
  }

  function notesFor(bookId) {
    return notes.filter((note) => note.book === bookId);
  }

  function addBook(book) {
    books.push(cloneBook(book));
    mutations += 1;
  }

  function addNote(note) {
    notes.push(cloneNote(note));
    mutations += 1;
  }

  function replaceBook(book) {
    for (let i = 0; i < books.length; i += 1) {
      if (books[i].id === book.id) {
        books[i] = cloneBook(book);
        mutations += 1;
        return true;
      }
    }
    return false;
  }

  function replaceNote(note) {
    for (let i = 0; i < notes.length; i += 1) {
      if (notes[i].id === note.id) {
        notes[i] = cloneNote(note);
        mutations += 1;
        return true;
      }
    }
    return false;
  }

  function dropBook(bookId) {
    for (let i = 0; i < books.length; i += 1) {
      if (books[i].id === bookId) {
        books.splice(i, 1);
        mutations += 1;
        return true;
      }
    }
    return false;
  }

  function dropNote(noteId) {
    for (let i = 0; i < notes.length; i += 1) {
      if (notes[i].id === noteId) {
        notes.splice(i, 1);
        mutations += 1;
        return true;
      }
    }
    return false;
  }

  function maxChapter(bookId) {
    let maximum = 0;
    for (const note of notes) {
      if (note.book === bookId && note.chapter > maximum) maximum = note.chapter;
    }
    return maximum;
  }

  function counts() {
    return { books: books.length, notes: notes.length };
  }

  return { books, notes, findBook, findNote, notesFor, addBook, addNote,
    replaceBook, replaceNote, dropBook, dropNote, maxChapter, counts };
}

module.exports = { createRegistry };
