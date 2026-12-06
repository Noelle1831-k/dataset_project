"use strict";

const MAX_BOOKS = 512;
const MAX_NOTES = 4096;
const MAX_HISTORY = 8192;
const MAX_UNDO = 1000;

class Book {
  constructor(bid, title, author, pages, category) {
    this.bid = bid;
    this.title = title;
    this.author = author;
    this.pages = pages;
    this.category = category;
  }
}

class Note {
  constructor(nid, bid, chapter, kind, words, tag) {
    this.nid = nid;
    this.bid = bid;
    this.chapter = chapter;
    this.kind = kind;
    this.words = words;
    this.tag = tag;
  }

  copy() {
    return new Note(this.nid, this.bid, this.chapter, this.kind, this.words, this.tag);
  }
}

class Store {
  constructor() {
    this.books = new Map();
    this.notes = new Map();
    this.bookOrder = [];
    this.noteOrder = [];
    this.history = [];
  }

  bookCount() {
    return this.books.size;
  }

  noteCount() {
    return this.notes.size;
  }

  getBook(bid) {
    return this.books.get(bid);
  }

  getNote(nid) {
    return this.notes.get(nid);
  }

  addBook(book) {
    this.books.set(book.bid, book);
    this.bookOrder.push(book.bid);
  }

  addNote(note) {
    this.notes.set(note.nid, note);
    this.noteOrder.push(note.nid);
  }

  dropNote(nid) {
    const note = this.notes.get(nid);
    if (note === undefined) {
      return null;
    }
    this.notes.delete(nid);
    const at = this.noteOrder.indexOf(nid);
    if (at >= 0) {
      this.noteOrder.splice(at, 1);
    }
    return note;
  }

  dropBook(bid) {
    const book = this.books.get(bid);
    if (book === undefined) {
      return null;
    }
    this.books.delete(bid);
    const at = this.bookOrder.indexOf(bid);
    if (at >= 0) {
      this.bookOrder.splice(at, 1);
    }
    return book;
  }

  notesOf(bid) {
    const found = [];
    for (let i = 0; i < this.noteOrder.length; i += 1) {
      const note = this.notes.get(this.noteOrder[i]);
      if (note.bid === bid) {
        found.push(note);
      }
    }
    return found;
  }
}

module.exports = {
  MAX_BOOKS,
  MAX_NOTES,
  MAX_HISTORY,
  MAX_UNDO,
  Book,
  Note,
  Store,
};
