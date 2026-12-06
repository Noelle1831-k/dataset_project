"use strict";

const parser = require("./parser");
const store = require("./store");

function matchText(haystack, needle) {
  return haystack.toLowerCase().indexOf(needle) >= 0;
}

function matches(book, mode, query) {
  if (mode === "title") {
    return matchText(book.title, query);
  }
  if (mode === "author") {
    return matchText(book.author, query);
  }
  if (mode === "tag") {
    return book.tags.indexOf(query) >= 0;
  }
  if (mode === "any") {
    if (matchText(book.title, query)) {
      return true;
    }
    if (matchText(book.author, query)) {
      return true;
    }
    return book.tags.indexOf(query) >= 0;
  }
  return false;
}

function search(lib, mode, query) {
  const hits = [];
  const books = store.allBooks(lib);
  for (let index = 0; index < books.length; index += 1) {
    const book = books[index];
    if (matches(book, mode, query)) {
      hits.push(book);
    }
  }
  return hits;
}

function filterByTag(lib, tag) {
  const hits = [];
  const books = store.allBooks(lib);
  for (let index = 0; index < books.length; index += 1) {
    const book = books[index];
    if (book.tags.indexOf(tag) >= 0) {
      hits.push(book);
    }
  }
  return hits;
}

function selectTag(lib, tag) {
  if (tag === "") {
    return store.allBooks(lib);
  }
  const lowered = tag.toLowerCase();
  if (!parser.validTag(lowered)) {
    return null;
  }
  return filterByTag(lib, lowered);
}

module.exports = {
  matchText: matchText,
  matches: matches,
  search: search,
  filterByTag: filterByTag,
  selectTag: selectTag
};
