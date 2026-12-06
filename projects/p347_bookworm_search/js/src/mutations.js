"use strict";

const parser = require("./parser");
const store = require("./store");
const historyModule = require("./history");

const UPDATABLE = ["title", "author", "year", "pages", "rating", "tags"];

function codeError(code) {
  if (code === parser.BAD_RANGE) {
    return parser.ERR_BAD_RANGE;
  }
  return parser.ERR_BAD_VALUE;
}

function addBook(lib, hist, rest) {
  const fields = parser.splitFields(rest, 7);
  if (fields === null) {
    return { ok: false, message: parser.ERR_ARG_COUNT };
  }
  const bookId = fields[0];
  if (!parser.validId(bookId)) {
    return { ok: false, message: parser.ERR_BAD_ID };
  }
  if (store.has(lib, bookId)) {
    return { ok: false, message: parser.ERR_DUP_ID };
  }
  if (store.full(lib)) {
    return { ok: false, message: parser.ERR_LIMIT };
  }
  if (!parser.validText(fields[1]) || !parser.validText(fields[2])) {
    return { ok: false, message: parser.ERR_BAD_VALUE };
  }
  const year = parser.parseInteger(fields[3], 1000, 2100);
  if (year.code !== parser.OK) {
    return { ok: false, message: codeError(year.code) };
  }
  const pages = parser.parseInteger(fields[4], 1, 100000);
  if (pages.code !== parser.OK) {
    return { ok: false, message: codeError(pages.code) };
  }
  const rating = parser.parseInteger(fields[5], 0, 10000);
  if (rating.code !== parser.OK) {
    return { ok: false, message: codeError(rating.code) };
  }
  const tags = parser.parseTags(fields[6]);
  if (tags.code !== parser.OK) {
    return { ok: false, message: codeError(tags.code) };
  }
  const book = store.makeBook(bookId, fields[1].trim(), fields[2].trim(),
    year.value, pages.value, rating.value, tags.tags);
  if (!store.insert(lib, book)) {
    return { ok: false, message: parser.ERR_LIMIT };
  }
  hist.recordAdd(book);
  return { ok: true, message: "OK ADD " + bookId };
}

function updateBook(lib, hist, rest) {
  const fields = parser.splitFields(rest, 3);
  if (fields === null) {
    return { ok: false, message: parser.ERR_ARG_COUNT };
  }
  const bookId = fields[0];
  const field = fields[1];
  if (!parser.validId(bookId)) {
    return { ok: false, message: parser.ERR_BAD_ID };
  }
  if (UPDATABLE.indexOf(field) < 0) {
    return { ok: false, message: parser.ERR_BAD_FIELD };
  }
  const book = store.get(lib, bookId);
  if (book === null) {
    return { ok: false, message: parser.ERR_NOT_FOUND };
  }
  const oldText = store.fieldText(book, field);
  const parsed = parser.parseField(field, fields[2]);
  if (parsed.code !== parser.OK) {
    return { ok: false, message: codeError(parsed.code) };
  }
  const oldSnap = store.snapshot(book);
  if (field === "title") {
    book.title = parsed.value;
  } else if (field === "author") {
    book.author = parsed.value;
  } else if (field === "year") {
    book.year = parsed.value;
  } else if (field === "pages") {
    book.pages = parsed.value;
  } else if (field === "rating") {
    book.rating = parsed.value;
  } else {
    book.tags = parsed.value.slice();
  }
  hist.recordUpdate(bookId, oldSnap);
  const newText = store.fieldText(book, field);
  return { ok: true, message: "OK UPDATE " + bookId + "|" + field + "|" + oldText + "|" + newText };
}

function deleteBook(lib, hist, rest) {
  if (rest === "") {
    return { ok: false, message: parser.ERR_ARG_COUNT };
  }
  const bookId = rest.trim();
  if (bookId.indexOf("|") >= 0) {
    return { ok: false, message: parser.ERR_ARG_COUNT };
  }
  if (!parser.validId(bookId)) {
    return { ok: false, message: parser.ERR_BAD_ID };
  }
  const book = store.get(lib, bookId);
  if (book === null) {
    return { ok: false, message: parser.ERR_NOT_FOUND };
  }
  store.drop(lib, bookId);
  hist.recordDelete(book);
  return { ok: true, message: "OK DEL " + bookId };
}

module.exports = {
  addBook: addBook,
  updateBook: updateBook,
  deleteBook: deleteBook
};
