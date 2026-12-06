"use strict";

const parser = require("./parser");
const store = require("./store");

const HISTORY_LIMIT = 500;

class History {
  constructor(limit) {
    this.limit = typeof limit === "number" ? limit : HISTORY_LIMIT;
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  empty() {
    return this.entries.length === 0;
  }

  push(entry) {
    this.entries.push(entry);
    while (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  recordAdd(book) {
    this.push({ op: "ADD", id: book.id, old: null, next: store.snapshot(book) });
  }

  recordUpdate(bookId, oldSnap) {
    this.push({ op: "UPDATE", id: bookId, old: oldSnap, next: null });
  }

  recordDelete(book) {
    this.push({ op: "DEL", id: book.id, old: store.snapshot(book), next: null });
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }

  kinds() {
    return this.entries.map((entry) => entry.op);
  }
}

function rebuild(snap) {
  return store.makeBook(snap.id, snap.title, snap.author, snap.year,
    snap.pages, snap.rating, snap.tags);
}

function performUndo(lib, hist) {
  const entry = hist.pop();
  if (entry === null) {
    return { ok: false, message: parser.ERR_EMPTY_HISTORY };
  }
  const bookId = entry.id;
  if (entry.op === "ADD") {
    store.drop(lib, bookId);
  } else if (entry.op === "UPDATE") {
    const book = store.get(lib, bookId);
    if (book === null) {
      if (!store.insert(lib, rebuild(entry.old))) {
        return { ok: false, message: parser.ERR_LIMIT };
      }
    } else {
      store.restore(book, entry.old);
    }
  } else if (entry.op === "DEL") {
    if (store.has(lib, bookId)) {
      store.drop(lib, bookId);
    }
    if (store.full(lib)) {
      return { ok: false, message: parser.ERR_LIMIT };
    }
    store.reinsert(lib, rebuild(entry.old));
  }
  return { ok: true, message: "OK UNDO " + entry.op + "|" + bookId };
}

module.exports = {
  HISTORY_LIMIT: HISTORY_LIMIT,
  History: History,
  rebuild: rebuild,
  performUndo: performUndo
};
