"use strict";

const { parseInteger, validWord } = require("./lexer");

const MIN_YEAR = 1000;
const MAX_YEAR = 2100;
const MIN_RATING = 0;
const MAX_RATING = 5;
const MAX_ID = 24;
const MAX_SHELF = 16;
const MAX_NOTE = 32;
const MAX_TEXT = 40;
const SORTS = ["rating", "year", "title", "id"];
const ORDERS = ["asc", "desc"];

function has(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function checkString(value, limit) {
  const error = validWord(value, limit);
  return error ? { value: null, error } : { value, error: null };
}

function buildBook(fields) {
  const required = ["id", "title", "author", "year", "shelf", "rating"];
  for (const key of required) {
    if (!has(fields, key)) return { book: null, error: "ERR ARG" };
  }
  for (const key of Object.keys(fields)) {
    if (!required.includes(key) && key !== "note") return { book: null, error: "ERR ARG" };
  }
  const id = checkString(fields.id, MAX_ID);
  if (id.error) return { book: null, error: id.error };
  const title = checkString(fields.title, MAX_TEXT);
  if (title.error) return { book: null, error: title.error };
  const author = checkString(fields.author, MAX_TEXT);
  if (author.error) return { book: null, error: author.error };
  const year = parseInteger(fields.year, MIN_YEAR, MAX_YEAR);
  if (year.error) return { book: null, error: year.error };
  const rating = parseInteger(fields.rating, MIN_RATING, MAX_RATING);
  if (rating.error) return { book: null, error: rating.error };
  const shelf = checkString(fields.shelf, MAX_SHELF);
  if (shelf.error) return { book: null, error: shelf.error };
  const note = has(fields, "note") ? fields.note : "-";
  const checkedNote = checkString(note, MAX_NOTE);
  if (checkedNote.error) return { book: null, error: checkedNote.error };
  return {
    book: {
      bookId: id.value,
      title: title.value,
      author: author.value,
      year: year.value,
      shelf: shelf.value,
      rating: rating.value,
      note: checkedNote.value,
    },
    error: null,
  };
}

function buildUpdate(book, fields) {
  for (const key of Object.keys(fields)) {
    if (!["id", "rating", "shelf", "note"].includes(key)) {
      return { book: null, error: "ERR ARG" };
    }
  }
  if (!has(fields, "rating") && !has(fields, "shelf") && !has(fields, "note")) {
    return { book: null, error: "ERR ARG" };
  }
  const changed = Object.assign({}, book);
  if (has(fields, "rating")) {
    const rating = parseInteger(fields.rating, MIN_RATING, MAX_RATING);
    if (rating.error) return { book: null, error: rating.error };
    changed.rating = rating.value;
  }
  if (has(fields, "shelf")) {
    const shelf = checkString(fields.shelf, MAX_SHELF);
    if (shelf.error) return { book: null, error: shelf.error };
    changed.shelf = shelf.value;
  }
  if (has(fields, "note")) {
    const note = checkString(fields.note, MAX_NOTE);
    if (note.error) return { book: null, error: note.error };
    changed.note = note.value;
  }
  return { book: changed, error: null };
}

module.exports = {
  buildBook,
  buildUpdate,
  SORTS,
  ORDERS,
  MIN_YEAR,
  MAX_YEAR,
  MAX_SHELF,
  MAX_NOTE,
};
