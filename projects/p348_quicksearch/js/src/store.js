"use strict";

const CAPACITY = 512;

function newStore() {
  return { books: [], reading: [], history: [] };
}

function makeBook(bookId, year, score, title, author, summary) {
  return { id: bookId, year, score, title, author, summary };
}

function findIndex(state, bookId) {
  for (let i = 0; i < state.books.length; i += 1) {
    if (state.books[i].id === bookId) {
      return i;
    }
  }
  return -1;
}

function findBook(state, bookId) {
  const index = findIndex(state, bookId);
  return index < 0 ? null : state.books[index];
}

function addBook(state, book) {
  if (state.books.length >= CAPACITY) {
    return false;
  }
  state.books.push(book);
  return true;
}

function removeIndex(state, index) {
  const book = state.books[index];
  state.books.splice(index, 1);
  return book;
}

function isReading(state, bookId) {
  return state.reading.indexOf(bookId) >= 0;
}

function addReading(state, bookId) {
  if (isReading(state, bookId)) {
    return false;
  }
  state.reading.push(bookId);
  return true;
}

function removeReading(state, bookId) {
  const index = state.reading.indexOf(bookId);
  if (index < 0) {
    return false;
  }
  state.reading.splice(index, 1);
  return true;
}

module.exports = {
  CAPACITY,
  newStore,
  makeBook,
  findIndex,
  findBook,
  addBook,
  removeIndex,
  isReading,
  addReading,
  removeReading,
};
