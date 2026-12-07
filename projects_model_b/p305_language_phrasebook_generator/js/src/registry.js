"use strict";

const { cloneBook } = require("./domain");

const MAX_BOOKS = 128;
const MAX_PHRASES = 16;

function createRegistry() {
  const books = new Map();
  return {
    count() {
      return books.size;
    },
    add(book) {
      books.set(book.bookId, book);
    },
    get(bookId) {
      const found = books.get(bookId);
      return found === undefined ? null : found;
    },
    remove(bookId) {
      books.delete(bookId);
    },
    restore(book) {
      books.set(book.bookId, cloneBook(book));
    },
    ids() {
      return Array.from(books.keys()).sort();
    }
  };
}

module.exports = { MAX_BOOKS, MAX_PHRASES, createRegistry };
