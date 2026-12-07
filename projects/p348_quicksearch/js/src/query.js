"use strict";

const ranking = require("./ranking");

function searchMatches(state, term) {
  const needle = term.toLowerCase();
  const matches = [];
  for (const book of state.books) {
    const relevance = ranking.bookRelevance(book, needle);
    if (relevance > 0) {
      matches.push({ book, relevance });
    }
  }
  return matches;
}

function yearRange(state, low, high) {
  const selected = [];
  for (const book of state.books) {
    if (book.year >= low && book.year <= high) {
      selected.push(book);
    }
  }
  return selected;
}

function allBooks(state) {
  return state.books.slice();
}

module.exports = { searchMatches, yearRange, allBooks };
