"use strict";

const { decodeInt, lowerToken, validText } = require("./lexer");
const { SORTS, ORDERS } = require("./domain");

const SEARCH_KEYS = ["query", "limit"];
const FILTER_KEYS = ["genre", "year_min", "year_max", "min_words",
                     "max_words", "min_rating", "sort", "order", "limit"];

function own(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function parseSearch(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!SEARCH_KEYS.includes(key)) {
      return { ok: false, error: "BAD_ARG" };
    }
  }
  if (!own(pairs, "query") || !validText(pairs.query, 48)) {
    return { ok: false, error: "BAD_ARG" };
  }
  const limitText = own(pairs, "limit") ? pairs.limit : "5";
  const limit = decodeInt(limitText, 1, 50);
  if (!limit.ok) {
    return { ok: false, error: limit.error };
  }
  return { ok: true, query: lowerToken(pairs.query), limit: limit.value };
}

function relevance(book, query) {
  const title = lowerToken(book.title);
  const author = lowerToken(book.author);
  const genre = lowerToken(book.genre);
  let score = 0;
  if (title.includes(query)) {
    score += 1000;
  }
  if (author.includes(query)) {
    score += 500;
  }
  if (genre.includes(query)) {
    score += 300;
  }
  if (query === title) {
    score += 200;
  }
  return score;
}

function searchBooks(books, query, limit) {
  const hits = [];
  for (const book of books) {
    const score = relevance(book, query);
    if (score > 0) {
      hits.push({ book, score });
    }
  }
  hits.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.book.rating !== right.book.rating) {
      return right.book.rating - left.book.rating;
    }
    return left.book.id - right.book.id;
  });
  return hits.slice(0, limit);
}

function parseFilter(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!FILTER_KEYS.includes(key)) {
      return { ok: false, error: "BAD_ARG" };
    }
  }
  const criteria = {
    genre: null, year_min: null, year_max: null, min_words: null,
    max_words: null, min_rating: null, sort: "rating", order: "desc", limit: 20,
  };
  if (own(pairs, "genre")) {
    if (!validText(pairs.genre, 20)) {
      return { ok: false, error: "BAD_ARG" };
    }
    criteria.genre = lowerToken(pairs.genre);
  }
  const ranges = {
    year_min: [0, 9999], year_max: [0, 9999], min_words: [0, 10000000],
    max_words: [0, 10000000], min_rating: [0, 10000],
  };
  for (const key of Object.keys(ranges)) {
    if (own(pairs, key)) {
      const decoded = decodeInt(pairs[key], ranges[key][0], ranges[key][1]);
      if (!decoded.ok) {
        return { ok: false, error: decoded.error };
      }
      criteria[key] = decoded.value;
    }
  }
  if (own(pairs, "sort")) {
    if (!SORTS.includes(pairs.sort)) {
      return { ok: false, error: "BAD_ARG" };
    }
    criteria.sort = pairs.sort;
  }
  if (own(pairs, "order")) {
    if (!ORDERS.includes(pairs.order)) {
      return { ok: false, error: "BAD_ARG" };
    }
    criteria.order = pairs.order;
  }
  const limit = decodeInt(own(pairs, "limit") ? pairs.limit : "20", 1, 100);
  if (!limit.ok) {
    return { ok: false, error: limit.error };
  }
  criteria.limit = limit.value;
  if (criteria.year_min !== null && criteria.year_max !== null &&
      criteria.year_min > criteria.year_max) {
    return { ok: false, error: "RANGE" };
  }
  if (criteria.min_words !== null && criteria.max_words !== null &&
      criteria.min_words > criteria.max_words) {
    return { ok: false, error: "RANGE" };
  }
  return { ok: true, criteria };
}

function matches(book, criteria) {
  if (criteria.genre !== null && lowerToken(book.genre) !== criteria.genre) {
    return false;
  }
  if (criteria.year_min !== null && book.year < criteria.year_min) {
    return false;
  }
  if (criteria.year_max !== null && book.year > criteria.year_max) {
    return false;
  }
  if (criteria.min_words !== null && book.words < criteria.min_words) {
    return false;
  }
  if (criteria.max_words !== null && book.words > criteria.max_words) {
    return false;
  }
  if (criteria.min_rating !== null && book.rating < criteria.min_rating) {
    return false;
  }
  return true;
}

function compareBooks(left, right, field, order) {
  let leftValue;
  let rightValue;
  if (field === "title") {
    leftValue = lowerToken(left.title);
    rightValue = lowerToken(right.title);
  } else {
    leftValue = left[field];
    rightValue = right[field];
  }
  if (leftValue !== rightValue) {
    if (order === "desc") {
      return leftValue > rightValue ? -1 : 1;
    }
    return leftValue < rightValue ? -1 : 1;
  }
  if (left.id === right.id) {
    return 0;
  }
  return left.id < right.id ? -1 : 1;
}

function filterBooks(books, criteria) {
  const selected = books.filter((book) => matches(book, criteria));
  selected.sort((left, right) =>
    compareBooks(left, right, criteria.sort, criteria.order));
  return selected.slice(0, criteria.limit);
}

module.exports = { parseSearch, searchBooks, parseFilter, filterBooks };
