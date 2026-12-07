"use strict";

const { LexError } = require("./lexer");

function createRegistry() {
  const books = new Map();
  const order = [];
  const genres = new Map();

  function retally(genre, delta) {
    const left = (genres.get(genre) || 0) + delta;
    if (left <= 0) genres.delete(genre);
    else genres.set(genre, left);
  }

  function add(book) {
    if (books.has(book.bid)) throw new LexError("DUPLICATE", book.bid);
    books.set(book.bid, book);
    order.push(book.bid);
    genres.set(book.genre, (genres.get(book.genre) || 0) + 1);
  }

  function get(bid) {
    return books.get(bid);
  }

  function requireBook(bid) {
    const found = books.get(bid);
    if (found === undefined) throw new LexError("NOT_FOUND", bid);
    return found;
  }

  function replace(book) {
    const old = requireBook(book.bid);
    retally(old.genre, -1);
    books.set(book.bid, book);
    genres.set(book.genre, (genres.get(book.genre) || 0) + 1);
  }

  function remove(bid) {
    const old = requireBook(bid);
    books.delete(bid);
    const at = order.indexOf(bid);
    if (at >= 0) order.splice(at, 1);
    retally(old.genre, -1);
    return old;
  }

  function allBooks() {
    return order.map((bid) => books.get(bid));
  }

  function genreCounts() {
    return Object.fromEntries(genres);
  }

  function size() {
    return books.size;
  }

  return { add, get, requireBook, replace, remove, allBooks, genreCounts, size };
}

module.exports = { createRegistry };
