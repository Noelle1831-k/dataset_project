"use strict";

const {
  ParseError,
  parseInteger,
  parseWord,
  parseField,
  requireCount,
} = require("./parser");
const { Book } = require("./store");

function addBook(store, history, tokens) {
  requireCount(tokens, 6);
  const bookId = parseWord(tokens[1]);
  const title = parseWord(tokens[2]);
  const total = parseInteger(tokens[3], 1, 1000000);
  const genre = parseWord(tokens[4]);
  const priority = parseInteger(tokens[5], 0, 100);
  if (store.get(bookId) !== undefined) {
    throw new ParseError("ERR DUP");
  }
  history.record(store.snapshot());
  store.add(new Book(bookId, title, total, genre, priority));
  return [`OK ADD ${bookId}`];
}

function logProgress(store, history, tokens) {
  requireCount(tokens, 3);
  const book = store.get(parseWord(tokens[1]));
  if (book === undefined) {
    throw new ParseError("ERR NOT_FOUND");
  }
  const pages = parseInteger(tokens[2], 1, 1000000);
  if (book.status() === 2) {
    throw new ParseError("ERR STATE");
  }
  history.record(store.snapshot());
  const updated = book.pagesRead + pages;
  book.pagesRead = updated >= book.total ? book.total : updated;
  return [`OK LOG ${book.bookId} ${book.pagesRead} ${book.statusName()}`];
}

function editBook(store, history, tokens) {
  requireCount(tokens, 4);
  const book = store.get(parseWord(tokens[1]));
  if (book === undefined) {
    throw new ParseError("ERR NOT_FOUND");
  }
  const field = parseField(tokens[2]);
  let value;
  if (field === "TITLE" || field === "GENRE") {
    value = parseWord(tokens[3]);
  } else if (field === "TOTAL") {
    value = parseInteger(tokens[3], 1, 1000000);
  } else {
    value = parseInteger(tokens[3], 0, 100);
  }
  history.record(store.snapshot());
  if (field === "TITLE") {
    book.title = value;
  } else if (field === "GENRE") {
    book.genre = value;
  } else if (field === "PRIORITY") {
    book.priority = value;
  } else {
    book.total = value;
    if (book.pagesRead > value) {
      book.pagesRead = value;
    }
  }
  return [`OK EDIT ${book.bookId} ${field} ${value}`];
}

function deleteBook(store, history, tokens) {
  requireCount(tokens, 2);
  const bookId = parseWord(tokens[1]);
  if (store.get(bookId) === undefined) {
    throw new ParseError("ERR NOT_FOUND");
  }
  history.record(store.snapshot());
  store.remove(bookId);
  return [`OK DEL ${bookId}`];
}

function setGoal(store, history, tokens) {
  requireCount(tokens, 2);
  const goal = parseInteger(tokens[1], 0, 10000000);
  history.record(store.snapshot());
  store.goal = goal;
  return goal;
}

module.exports = { addBook, logProgress, editBook, deleteBook, setGoal };
