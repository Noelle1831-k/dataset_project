"use strict";

const parser = require("./parser");

const MAX_BOOKS = 2000;

function makeBook(bookId, title, author, year, pages, rating, tags) {
  return {
    id: bookId,
    title: title,
    author: author,
    year: year,
    pages: pages,
    rating: rating,
    tags: tags.slice()
  };
}

function tagStr(book) {
  if (book.tags.length === 0) {
    return "-";
  }
  return book.tags.join(",");
}

function snapshot(book) {
  return {
    id: book.id,
    title: book.title,
    author: book.author,
    year: book.year,
    pages: book.pages,
    rating: book.rating,
    tags: book.tags.slice()
  };
}

function restore(book, snap) {
  book.title = snap.title;
  book.author = snap.author;
  book.year = snap.year;
  book.pages = snap.pages;
  book.rating = snap.rating;
  book.tags = snap.tags.slice();
}

function fieldText(book, field) {
  if (field === "title") {
    return book.title;
  }
  if (field === "author") {
    return book.author;
  }
  if (field === "year") {
    return String(book.year);
  }
  if (field === "pages") {
    return String(book.pages);
  }
  if (field === "rating") {
    return String(book.rating);
  }
  if (field === "tags") {
    return tagStr(book);
  }
  return "-";
}

function createStore(capacity) {
  const limit = typeof capacity === "number" ? capacity : MAX_BOOKS;
  return { capacity: limit, books: new Map(), ids: [] };
}

function count(lib) {
  return lib.ids.length;
}

function full(lib) {
  return lib.ids.length >= lib.capacity;
}

function has(lib, bookId) {
  return lib.books.has(bookId);
}

function get(lib, bookId) {
  const found = lib.books.get(bookId);
  if (found === undefined) {
    return null;
  }
  return found;
}

function insert(lib, book) {
  if (lib.books.has(book.id) || full(lib)) {
    return false;
  }
  lib.books.set(book.id, book);
  lib.ids.push(book.id);
  lib.ids.sort();
  return true;
}

function drop(lib, bookId) {
  if (!lib.books.has(bookId)) {
    return null;
  }
  const book = lib.books.get(bookId);
  lib.books.delete(bookId);
  lib.ids = lib.ids.filter((item) => item !== bookId);
  return book;
}

function reinsert(lib, book) {
  lib.books.set(book.id, book);
  if (lib.ids.indexOf(book.id) < 0) {
    lib.ids.push(book.id);
    lib.ids.sort();
  }
  return true;
}

function allBooks(lib) {
  const result = [];
  for (let index = 0; index < lib.ids.length; index += 1) {
    const bookId = lib.ids[index];
    const book = lib.books.get(bookId);
    if (book !== undefined) {
      result.push(book);
    }
  }
  return result;
}

function clear(lib) {
  lib.books = new Map();
  lib.ids = [];
}

module.exports = {
  MAX_BOOKS: MAX_BOOKS,
  makeBook: makeBook,
  tagStr: tagStr,
  snapshot: snapshot,
  restore: restore,
  fieldText: fieldText,
  createStore: createStore,
  count: count,
  full: full,
  has: has,
  get: get,
  insert: insert,
  drop: drop,
  reinsert: reinsert,
  allBooks: allBooks,
  clear: clear
};
