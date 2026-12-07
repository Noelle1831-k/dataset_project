"use strict";

function compareBooks(left, right) {
  if (left.rating !== right.rating) {
    return right.rating - left.rating;
  }
  if (left.title < right.title) {
    return -1;
  }
  if (left.title > right.title) {
    return 1;
  }
  if (left.bookId < right.bookId) {
    return -1;
  }
  if (left.bookId > right.bookId) {
    return 1;
  }
  return 0;
}

function sortBooks(books) {
  const ordered = books.slice();
  ordered.sort(compareBooks);
  return ordered;
}

function rankTop(books, count) {
  const ordered = sortBooks(books);
  const limit = count > 0 ? count : 0;
  return ordered.slice(0, limit);
}

function topBook(books) {
  const ordered = sortBooks(books);
  if (ordered.length === 0) {
    return null;
  }
  return ordered[0];
}

function sortedRatings(books) {
  if (books.length === 0) {
    return [];
  }
  const values = [];
  for (const book of books) {
    values.push(book.rating);
  }
  values.sort((a, b) => a - b);
  return values;
}

module.exports = { compareBooks, sortBooks, rankTop, topBook, sortedRatings };
