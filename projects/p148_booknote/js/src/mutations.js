"use strict";

const history = require("./history");
const parser = require("./parser");
const storeModule = require("./store");
const Book = storeModule.Book;
const Note = storeModule.Note;

function handleBook(store, args) {
  if (args.length !== 5) {
    return ["ERR ARG_COUNT"];
  }
  let bid;
  let title;
  let author;
  let pages;
  let category;
  try {
    bid = parser.requireId(args[0]);
    title = parser.requireToken(args[1]);
    author = parser.requireToken(args[2]);
    pages = parser.parseUint(args[3], 1, parser.MAX_PAGES, "BAD_NUM");
    category = parser.requireToken(args[4]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  if (store.getBook(bid) !== undefined) {
    return ["ERR DUP_ID"];
  }
  if (store.bookCount() >= storeModule.MAX_BOOKS) {
    return ["ERR CAP_FULL"];
  }
  const book = new Book(bid, title, author, pages, category);
  store.addBook(book);
  history.recordBook(store, book);
  return ["OK BOOK " + bid + " " + String(pages)];
}

function handleNote(store, args) {
  if (args.length !== 6) {
    return ["ERR ARG_COUNT"];
  }
  let nid;
  let bid;
  let chapter;
  try {
    nid = parser.requireId(args[0]);
    bid = parser.requireId(args[1]);
    chapter = parser.parseUint(args[2], 1, parser.MAX_CHAPTER, "BAD_NUM");
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  const kind = args[3];
  if (parser.kindWeight(kind) < 0) {
    return ["ERR BAD_KIND"];
  }
  let words;
  let tag;
  try {
    words = parser.parseUint(args[4], 0, parser.MAX_WORDS, "BAD_NUM");
    tag = parser.requireToken(args[5]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  if (store.getBook(bid) === undefined) {
    return ["ERR NO_BOOK"];
  }
  if (store.getNote(nid) !== undefined) {
    return ["ERR DUP_NOTE"];
  }
  if (store.noteCount() >= storeModule.MAX_NOTES) {
    return ["ERR CAP_FULL"];
  }
  const note = new Note(nid, bid, chapter, kind, words, tag);
  store.addNote(note);
  history.recordNote(store, note);
  const score = parser.noteScore(chapter, kind, words);
  return ["OK NOTE " + nid + " " + String(score)];
}

function handleRevise(store, args) {
  if (args.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  let nid;
  let words;
  let tag;
  try {
    nid = parser.requireId(args[0]);
    words = parser.parseUint(args[1], 0, parser.MAX_WORDS, "BAD_NUM");
    tag = parser.requireToken(args[2]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  const note = store.getNote(nid);
  if (note === undefined) {
    return ["ERR NO_NOTE"];
  }
  const oldWords = note.words;
  const oldTag = note.tag;
  note.words = words;
  note.tag = tag;
  history.recordRevise(store, note, oldWords, oldTag);
  const score = parser.noteScore(note.chapter, note.kind, words);
  return ["OK REVISE " + nid + " " + String(score)];
}

function handleDel(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let nid;
  try {
    nid = parser.requireId(args[0]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  const note = store.getNote(nid);
  if (note === undefined) {
    return ["ERR NO_NOTE"];
  }
  history.recordDel(store, note);
  store.dropNote(nid);
  return ["OK DEL " + nid];
}

function handleUndo(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let k;
  try {
    k = parser.parseUint(args[0], 1, storeModule.MAX_UNDO, "BAD_NUM");
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  const restored = history.undo(store, k);
  return ["OK UNDO " + String(k) + " " + String(restored)];
}

module.exports = { handleBook, handleNote, handleRevise, handleDel, handleUndo };
