"use strict";

const { ORDERS, SORTS, MAX_SHELF } = require("./domain");
const { allowedKeys, parseInteger, validWord } = require("./lexer");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function formatBook(book) {
  return "BOOK id=" + book.bookId + " title=" + book.title + " author=" + book.author +
    " year=" + book.year + " shelf=" + book.shelf + " rating=" + book.rating +
    " note=" + book.note;
}

function filterBooks(books, fields) {
  const allowed = allowedKeys(["shelf", "rating_min", "year_min", "year_max", "sort", "order", "limit"]);
  for (const key of Object.keys(fields)) {
    if (!allowed[key]) return { rows: null, error: "ERR ARG" };
  }
  const shelf = Object.prototype.hasOwnProperty.call(fields, "shelf") ? fields.shelf : null;
  if (shelf !== null && validWord(shelf, MAX_SHELF)) return { rows: null, error: "ERR ARG" };
  const ratingMin = parseInteger(fields.rating_min === undefined ? "0" : fields.rating_min, 0, 5);
  if (ratingMin.error) return { rows: null, error: ratingMin.error };
  const yearMin = parseInteger(fields.year_min === undefined ? "1000" : fields.year_min, 1000, 2100);
  if (yearMin.error) return { rows: null, error: yearMin.error };
  const yearMax = parseInteger(fields.year_max === undefined ? "2100" : fields.year_max, 1000, 2100);
  if (yearMax.error) return { rows: null, error: yearMax.error };
  if (yearMin.value > yearMax.value) return { rows: null, error: "ERR RANGE" };
  const sortKey = fields.sort === undefined ? "id" : fields.sort;
  if (!SORTS.includes(sortKey)) return { rows: null, error: "ERR ARG" };
  const order = fields.order === undefined ? "asc" : fields.order;
  if (!ORDERS.includes(order)) return { rows: null, error: "ERR ARG" };
  const limit = parseInteger(fields.limit === undefined ? "100" : fields.limit, 1, 100);
  if (limit.error) return { rows: null, error: limit.error };

  let selected = books.filter((book) => (shelf === null || book.shelf === shelf) &&
    book.rating >= ratingMin.value && book.year >= yearMin.value && book.year <= yearMax.value);
  const descending = order === "desc";
  if (sortKey === "id") {
    selected.sort((a, b) => descending ? compareText(b.bookId, a.bookId) : compareText(a.bookId, b.bookId));
  } else {
    selected.sort((a, b) => {
      const left = sortKey === "title" ? a.title : a[sortKey];
      const right = sortKey === "title" ? b.title : b[sortKey];
      if (left !== right) {
        const comparison = sortKey === "title" ? compareText(left, right) : left - right;
        return descending ? -comparison : comparison;
      }
      return compareText(a.bookId, b.bookId);
    });
  }
  selected = selected.slice(0, limit.value);
  return { rows: selected.map(formatBook), error: null };
}

function leaderboard(books, fields) {
  const allowed = allowedKeys(["k", "shelf"]);
  for (const key of Object.keys(fields)) {
    if (!allowed[key]) return { rows: null, error: "ERR ARG" };
  }
  const k = parseInteger(fields.k === undefined ? "10" : fields.k, 1, 50);
  if (k.error) return { rows: null, error: k.error };
  const shelf = Object.prototype.hasOwnProperty.call(fields, "shelf") ? fields.shelf : null;
  if (shelf !== null && validWord(shelf, MAX_SHELF)) return { rows: null, error: "ERR ARG" };
  const pool = books.filter((book) => shelf === null || book.shelf === shelf);
  pool.sort((a, b) => (b.rating - a.rating) || (b.year - a.year) || compareText(a.bookId, b.bookId));
  const rows = [];
  pool.slice(0, k.value).forEach((book, index) => {
    rows.push("RANK " + (index + 1) + " id=" + book.bookId + " rating=" + book.rating +
      " year=" + book.year + " shelf=" + book.shelf + " title=" + book.title);
  });
  return { rows, error: null };
}

module.exports = { filterBooks, leaderboard, formatBook, compareText };
