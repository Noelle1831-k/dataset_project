"use strict";

const ranking = require("./ranking");

function collect(store, scope, minRating, maxPages) {
  const selected = [];
  for (const book of store.books.values()) {
    if (scope !== "*" && book.shelf !== scope) {
      continue;
    }
    if (book.rating < minRating || book.pages > maxPages) {
      continue;
    }
    selected.push(book);
  }
  return ranking.sortBooks(selected);
}

function render(books) {
  const lines = ["RESULT " + books.length];
  for (let index = 0; index < books.length; index += 1) {
    const book = books[index];
    lines.push(
      "BOOK " + book.bookId + " " + book.shelf + " " + book.rating +
      " " + book.pages + " " + book.title
    );
  }
  return lines;
}

module.exports = { collect, render };
