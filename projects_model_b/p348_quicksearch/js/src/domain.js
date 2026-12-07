"use strict";

const { decodeInt, validText } = require("./lexer");

const FIELDS = ["id", "title", "author", "year", "genre", "words", "rating"];
const MUTABLE_FIELDS = ["title", "author", "year", "genre", "words", "rating"];
const TEXT_LIMITS = { title: 48, author: 32, genre: 20 };
const INT_LIMITS = {
  id: [1, 1000000],
  year: [0, 9999],
  words: [0, 10000000],
  rating: [0, 10000],
};
const SORTS = ["rating", "year", "words", "title", "id"];
const ORDERS = ["asc", "desc"];

function buildBook(pairs) {
  const keys = Object.keys(pairs);
  if (keys.length !== FIELDS.length) {
    return { ok: false, error: "BAD_ARG" };
  }
  for (const field of FIELDS) {
    if (!Object.prototype.hasOwnProperty.call(pairs, field)) {
      return { ok: false, error: "BAD_ARG" };
    }
  }
  const book = { id: 0, title: "", author: "", year: 0,
                 genre: "", words: 0, rating: 0 };
  for (const field of FIELDS) {
    const value = pairs[field];
    if (Object.prototype.hasOwnProperty.call(TEXT_LIMITS, field)) {
      if (!validText(value, TEXT_LIMITS[field])) {
        return { ok: false, error: "BAD_ARG" };
      }
      book[field] = value;
    } else {
      const decoded = decodeInt(value, INT_LIMITS[field][0],
                                INT_LIMITS[field][1]);
      if (!decoded.ok) {
        return { ok: false, error: decoded.error };
      }
      book[field] = decoded.value;
    }
  }
  return { ok: true, book };
}

function updateBook(book, pairs) {
  const keys = Object.keys(pairs);
  if (!Object.prototype.hasOwnProperty.call(pairs, "id") || keys.length < 2) {
    return { ok: false, error: "BAD_ARG" };
  }
  for (const key of keys) {
    if (key !== "id" && !MUTABLE_FIELDS.includes(key)) {
      return { ok: false, error: "BAD_ARG" };
    }
  }
  const result = Object.assign({}, book);
  for (const key of keys) {
    if (key === "id") {
      continue;
    }
    const value = pairs[key];
    if (Object.prototype.hasOwnProperty.call(TEXT_LIMITS, key)) {
      if (!validText(value, TEXT_LIMITS[key])) {
        return { ok: false, error: "BAD_ARG" };
      }
      result[key] = value;
    } else {
      const decoded = decodeInt(value, INT_LIMITS[key][0], INT_LIMITS[key][1]);
      if (!decoded.ok) {
        return { ok: false, error: decoded.error };
      }
      result[key] = decoded.value;
    }
  }
  return { ok: true, book: result };
}

function parseChoice(value, choices) {
  const token = value === undefined ? "" : value.toLowerCase();
  return choices.includes(token) ? token : null;
}

module.exports = {
  FIELDS, MUTABLE_FIELDS, TEXT_LIMITS, INT_LIMITS, SORTS, ORDERS,
  buildBook, updateBook, parseChoice,
};
