"use strict";

const PRINT_BASE = 32;
const PRINT_SPAN = 95;

class Book {
  constructor(bid, name, seq) {
    this.bid = bid;
    this.name = name;
    this.seq = seq;
  }
}

class Note {
  constructor(nid, book, prio, body, seq) {
    this.nid = nid;
    this.book = book;
    this.prio = prio;
    this.body = body;
    this.rev = 0;
    this.seq = seq;
    this.deleted = false;
  }

  size() {
    return this.body.length;
  }
}

function noteKey(bid, nid) {
  let total = 0;
  for (const ch of bid) {
    total += ch.charCodeAt(0) * 3;
  }
  for (const ch of nid) {
    total += ch.charCodeAt(0) * 5;
  }
  return total % PRINT_SPAN;
}

function scramble(plain, bid, nid) {
  const base = noteKey(bid, nid);
  let out = "";
  for (let i = 0; i < plain.length; i += 1) {
    const delta = (base + i * 7) % PRINT_SPAN;
    const code = ((plain.charCodeAt(i) - PRINT_BASE + delta) % PRINT_SPAN + PRINT_SPAN) % PRINT_SPAN + PRINT_BASE;
    out += String.fromCharCode(code);
  }
  return out;
}

function unscramble(cipher, bid, nid) {
  const base = noteKey(bid, nid);
  let out = "";
  for (let i = 0; i < cipher.length; i += 1) {
    const delta = (base + i * 7) % PRINT_SPAN;
    const code = ((cipher.charCodeAt(i) - PRINT_BASE - delta) % PRINT_SPAN + PRINT_SPAN) % PRINT_SPAN + PRINT_BASE;
    out += String.fromCharCode(code);
  }
  return out;
}

class Vault {
  constructor() {
    this.books = new Map();
    this.notes = new Map();
    this.bookSeq = 0;
    this.noteSeq = 0;
    this.undoStack = [];
  }

  addBook(bid, name) {
    this.bookSeq += 1;
    const book = new Book(bid, name, this.bookSeq);
    this.books.set(bid, book);
    return book;
  }

  addNote(nid, bid, prio, plain) {
    this.noteSeq += 1;
    const cipher = scramble(plain, bid, nid);
    const note = new Note(nid, bid, prio, cipher, this.noteSeq);
    this.notes.set(nid, note);
    return note;
  }

  dropBook(bid) {
    const doomed = [];
    for (const [nid, note] of this.notes) {
      if (note.book === bid) {
        doomed.push(nid);
      }
    }
    for (const nid of doomed) {
      this.notes.delete(nid);
    }
    this.books.delete(bid);
    return doomed.length;
  }

  activeNotes() {
    const out = [];
    for (const note of this.notes.values()) {
      if (!note.deleted) {
        out.push(note);
      }
    }
    return out;
  }

  activeCount() {
    let total = 0;
    for (const note of this.notes.values()) {
      if (!note.deleted) {
        total += 1;
      }
    }
    return total;
  }

  bookActiveCount(bid) {
    let total = 0;
    for (const note of this.notes.values()) {
      if (note.book === bid && !note.deleted) {
        total += 1;
      }
    }
    return total;
  }

  seqOfBook(bid) {
    const book = this.books.get(bid);
    if (book === undefined) {
      return 0;
    }
    return book.seq;
  }
}

module.exports = { Book, Note, Vault, noteKey, scramble, unscramble };
