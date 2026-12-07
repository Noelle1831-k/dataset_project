"use strict";

function createRegistry() {
  const books = new Map();
  const shelves = new Map();

  function get(bookId) {
    return books.get(bookId) || null;
  }

  function contains(bookId) {
    return books.has(bookId);
  }

  function add(book) {
    books.set(book.bookId, book);
    if (!shelves.has(book.shelf)) shelves.set(book.shelf, new Set());
    shelves.get(book.shelf).add(book.bookId);
  }

  function remove(bookId) {
    const book = books.get(bookId);
    if (book === undefined) return null;
    books.delete(bookId);
    const members = shelves.get(book.shelf);
    if (members) {
      members.delete(bookId);
      if (members.size === 0) shelves.delete(book.shelf);
    }
    return book;
  }

  function restore(bookId, previous) {
    const current = remove(bookId);
    if (previous !== null) add(previous);
    return current;
  }

  function allBooks() {
    return Array.from(books.keys())
      .sort((left, right) => (left < right ? -1 : left > right ? 1 : 0))
      .map((key) => books.get(key));
  }

  function count() {
    return books.size;
  }

  function shelfCounts() {
    const result = {};
    const names = Array.from(shelves.keys()).sort();
    for (const name of names) result[name] = shelves.get(name).size;
    return result;
  }

  function shelfSize(name) {
    return shelves.has(name) ? shelves.get(name).size : 0;
  }

  function clear() {
    books.clear();
    shelves.clear();
  }

  return { get, contains, add, remove, restore, allBooks, count, shelfCounts, shelfSize, clear };
}

module.exports = { createRegistry };
