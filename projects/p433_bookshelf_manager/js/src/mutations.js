"use strict";

const P = require("./parser");
const S = require("./store");

function createShelf(store, history, tokens) {
  if (tokens.length !== 3) {
    return "ARG";
  }
  const name = tokens[1];
  if (!P.validName(name)) {
    return "ARG";
  }
  const capacity = P.parseUint(tokens[2], 1, 500);
  if (capacity === null) {
    return "NUM";
  }
  if (store.shelves.has(name)) {
    return "DUP";
  }
  if (store.shelves.size >= S.MAX_SHELVES) {
    return "LIMIT";
  }
  history.record(store);
  store.shelves.set(name, new S.Shelf(name, capacity));
  return "OK";
}

function addBook(store, history, tokens) {
  if (tokens.length < 6) {
    return "ARG";
  }
  const bookId = tokens[1];
  const shelfName = tokens[2];
  if (!P.validName(bookId) || !P.validName(shelfName)) {
    return "ARG";
  }
  const rating = P.parseUint(tokens[3], 0, 100);
  if (rating === null) {
    return "RATING";
  }
  const pages = P.parseUint(tokens[4], 1, 10000);
  if (pages === null) {
    return "PAGES";
  }
  if (store.findBook(bookId) !== null) {
    return "DUP";
  }
  if (store.findShelf(shelfName) === null) {
    return "SHELF";
  }
  const title = P.joinFrom(tokens, 5);
  if (title.length > 80) {
    return "TITLE";
  }
  if (store.activeBookCount() >= S.MAX_BOOKS) {
    return "LIMIT";
  }
  if (store.shelfCount(shelfName) >= store.findShelf(shelfName).capacity) {
    return "CAPACITY";
  }
  history.record(store);
  store.books.set(bookId, new S.Book(bookId, shelfName, rating, pages, title));
  return "OK";
}

function updateBook(store, history, tokens) {
  if (tokens.length !== 5) {
    return "ARG";
  }
  const bookId = tokens[1];
  const shelfName = tokens[2];
  if (!P.validName(bookId) || !P.validName(shelfName)) {
    return "ARG";
  }
  const rating = P.parseUint(tokens[3], 0, 100);
  if (rating === null) {
    return "RATING";
  }
  const pages = P.parseUint(tokens[4], 1, 10000);
  if (pages === null) {
    return "PAGES";
  }
  const book = store.findBook(bookId);
  if (book === null) {
    return "ID";
  }
  const shelf = store.findShelf(shelfName);
  if (shelf === null) {
    return "SHELF";
  }
  if (book.shelf !== shelfName && store.shelfCount(shelfName) >= shelf.capacity) {
    return "CAPACITY";
  }
  history.record(store);
  book.shelf = shelfName;
  book.rating = rating;
  book.pages = pages;
  return "OK";
}

function removeBook(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ARG";
  }
  const bookId = tokens[1];
  if (!P.validName(bookId)) {
    return "ARG";
  }
  if (store.findBook(bookId) === null) {
    return "ID";
  }
  history.record(store);
  store.books.delete(bookId);
  return "OK";
}

module.exports = { createShelf, addBook, updateBook, removeBook };
