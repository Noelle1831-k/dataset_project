"use strict";

const {
  ParseError,
  parseInteger,
  parseStatus,
  parseWord,
} = require("./parser");
const ranking = require("./ranking");

function selectBooks(store, status = "all", genre = null) {
  const selected = [];
  for (const book of store.books.values()) {
    if (status !== "all" && book.statusName() !== status) {
      continue;
    }
    if (genre !== null && book.genre !== genre) {
      continue;
    }
    selected.push(book);
  }
  return selected;
}

function sortById(books) {
  return books.slice().sort((left, right) => {
    if (left.bookId < right.bookId) {
      return -1;
    }
    if (left.bookId > right.bookId) {
      return 1;
    }
    return 0;
  });
}

function formatBook(book) {
  return [
    "BOOK",
    book.bookId,
    book.title,
    book.genre,
    book.pagesRead,
    book.total,
    book.priority,
    book.statusName(),
  ].join(" ");
}

function runList(store, tokens) {
  let status = "all";
  let genre = null;
  let top = 0;
  if (tokens.length >= 2) {
    const mode = tokens[1].toUpperCase();
    if (mode === "STATUS" && tokens.length === 3) {
      status = parseStatus(tokens[2]);
    } else if (mode === "GENRE" && tokens.length === 3) {
      genre = parseWord(tokens[2]);
    } else if (mode === "TOP" && tokens.length === 3) {
      top = parseInteger(tokens[2], 1, 1000);
    } else {
      throw new ParseError("ERR SYNTAX");
    }
  }
  if (top > 0) {
    return ranking.rankBooks(selectBooks(store, status, genre), top);
  }
  return sortById(selectBooks(store, status, genre)).map(formatBook);
}

module.exports = { selectBooks, sortById, formatBook, runList };
