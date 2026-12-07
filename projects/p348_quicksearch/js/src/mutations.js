"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function validateBookArgs(tokens) {
  if (tokens.length !== 7) {
    return { book: null, error: "ERR ARGS" };
  }
  const bookId = parser.parseInteger(tokens[1]);
  const year = parser.parseInteger(tokens[2]);
  const score = parser.parseInteger(tokens[3]);
  if (bookId === null || year === null || score === null) {
    return { book: null, error: "ERR INT" };
  }
  if (bookId < 1 || bookId > 999999 || year < 0 || year > 2100) {
    return { book: null, error: "ERR RANGE" };
  }
  if (score < 0 || score > 10000) {
    return { book: null, error: "ERR RANGE" };
  }
  const title = parser.textField(tokens[4], 80);
  const author = parser.textField(tokens[5], 60);
  const summary = parser.textField(tokens[6], 200);
  if (title === null || author === null || summary === null) {
    return { book: null, error: "ERR FIELD" };
  }
  return { book: store.makeBook(bookId, year, score, title, author, summary), error: null };
}

function addBookCommand(state, tokens, out) {
  const checked = validateBookArgs(tokens);
  if (checked.error) {
    out.push(checked.error);
    return false;
  }
  const book = checked.book;
  if (store.findBook(state, book.id) !== null) {
    out.push("ERR EXISTS");
    return false;
  }
  if (!store.addBook(state, book)) {
    out.push("ERR CAPACITY");
    return false;
  }
  history.record(state, { kind: "ADD", bookId: book.id });
  out.push("OK ADD " + book.id);
  return true;
}

function updateBookCommand(state, tokens, out) {
  const checked = validateBookArgs(tokens);
  if (checked.error) {
    out.push(checked.error);
    return false;
  }
  const book = checked.book;
  const index = store.findIndex(state, book.id);
  if (index < 0) {
    out.push("ERR NOT_FOUND");
    return false;
  }
  const oldBook = { ...state.books[index] };
  state.books[index] = book;
  history.record(state, { kind: "UPDATE", book: oldBook });
  out.push("OK UPDATE " + book.id);
  return true;
}

function deleteBookCommand(state, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR ARGS");
    return false;
  }
  const bookId = parser.parseInteger(tokens[1]);
  if (bookId === null) {
    out.push("ERR INT");
    return false;
  }
  if (bookId < 1 || bookId > 999999) {
    out.push("ERR RANGE");
    return false;
  }
  const index = store.findIndex(state, bookId);
  if (index < 0) {
    out.push("ERR NOT_FOUND");
    return false;
  }
  const oldBook = { ...state.books[index] };
  const wasRead = store.isReading(state, bookId);
  store.removeIndex(state, index);
  if (wasRead) {
    store.removeReading(state, bookId);
  }
  history.record(state, { kind: "DEL", book: oldBook, wasRead });
  out.push("OK DEL " + bookId);
  return true;
}

function readBookCommand(state, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR ARGS");
    return false;
  }
  const bookId = parser.parseInteger(tokens[1]);
  if (bookId === null) {
    out.push("ERR INT");
    return false;
  }
  if (store.findBook(state, bookId) === null) {
    out.push("ERR NOT_FOUND");
    return false;
  }
  if (store.isReading(state, bookId)) {
    out.push("ERR DUP_READ");
    return false;
  }
  store.addReading(state, bookId);
  history.record(state, { kind: "READ", bookId });
  out.push("OK READ " + bookId);
  return true;
}

function dropBookCommand(state, tokens, out) {
  if (tokens.length !== 2) {
    out.push("ERR ARGS");
    return false;
  }
  const bookId = parser.parseInteger(tokens[1]);
  if (bookId === null) {
    out.push("ERR INT");
    return false;
  }
  if (!store.removeReading(state, bookId)) {
    out.push("ERR NOT_READ");
    return false;
  }
  history.record(state, { kind: "DROP", bookId });
  out.push("OK DROP " + bookId);
  return true;
}

module.exports = {
  validateBookArgs,
  addBookCommand,
  updateBookCommand,
  deleteBookCommand,
  readBookCommand,
  dropBookCommand,
};
