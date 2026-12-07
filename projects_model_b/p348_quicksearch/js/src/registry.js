"use strict";

function createRegistry() {
  const books = new Map();

  function add(book) {
    books.set(book.id, book);
  }

  function get(bookId) {
    const book = books.get(bookId);
    return book === undefined ? null : book;
  }

  function replace(book) {
    books.set(book.id, book);
  }

  function remove(bookId) {
    return books.delete(bookId);
  }

  function contains(bookId) {
    return books.has(bookId);
  }

  function allBooks() {
    return Array.from(books.values());
  }

  function size() {
    return books.size;
  }

  function snapshot() {
    return allBooks().map((book) => Object.assign({}, book));
  }

  function restore(snapshot) {
    books.clear();
    for (const book of snapshot) {
      books.set(book.id, Object.assign({}, book));
    }
  }

  return { add, get, replace, remove, contains, allBooks, size,
           snapshot, restore };
}

module.exports = { createRegistry };
