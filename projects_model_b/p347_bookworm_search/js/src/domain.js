"use strict";

const { LexError, keywordList, parseInteger, validId } = require("./lexer");

const STATUSES = ["available", "borrowed", "wishlist", "lost"];
const DEFAULT_STATUS = "available";
const RATING_LOW = 0;
const RATING_HIGH = 1000;
const YEAR_LOW = 1000;
const YEAR_HIGH = 2100;
const PAGES_LOW = 1;
const PAGES_HIGH = 100000;
const TEXT_LIMIT = 120;
const GENRE_LIMIT = 40;

function textField(value, name) {
  const text = String(value).trim();
  if (!text || text.includes("|") || text.length > TEXT_LIMIT) throw new LexError("BAD_ARG", name);
  return text;
}

function genreField(value) {
  const text = String(value).trim().toLowerCase();
  if (!text || text.length > GENRE_LIMIT) throw new LexError("BAD_ARG", "genre");
  return text;
}

function statusField(value) {
  const text = String(value).trim().toLowerCase();
  if (!STATUSES.includes(text)) throw new LexError("BAD_ARG", "status");
  return text;
}

function createBook(fields) {
  if (fields.length !== 8) throw new LexError("SYNTAX", "register arity");
  const bid = fields[0].trim();
  if (!validId(bid)) throw new LexError("BAD_ARG", "id");
  return {
    bid: bid,
    title: textField(fields[1], "title"),
    author: textField(fields[2], "author"),
    year: parseInteger(fields[3], YEAR_LOW, YEAR_HIGH, "year"),
    genre: genreField(fields[4]),
    keywords: keywordList(fields[5]),
    rating: parseInteger(fields[6], RATING_LOW, RATING_HIGH, "rating"),
    pages: parseInteger(fields[7], PAGES_LOW, PAGES_HIGH, "pages"),
    status: DEFAULT_STATUS,
  };
}

function renderBook(book) {
  const kw = book.keywords.length ? book.keywords.join(";") : "-";
  return [book.bid, book.title, book.author, String(book.year), book.genre, kw,
    String(book.rating), String(book.pages), book.status].join("|");
}

function patchBook(book, patch) {
  const next = Object.assign({}, book);
  let touched = 0;
  for (const key of Object.keys(patch)) {
    const raw = patch[key];
    if (key === "title") next.title = textField(raw, "title");
    else if (key === "author") next.author = textField(raw, "author");
    else if (key === "year") next.year = parseInteger(raw, YEAR_LOW, YEAR_HIGH, "year");
    else if (key === "genre") next.genre = genreField(raw);
    else if (key === "keywords") next.keywords = keywordList(raw);
    else if (key === "rating") next.rating = parseInteger(raw, RATING_LOW, RATING_HIGH, "rating");
    else if (key === "pages") next.pages = parseInteger(raw, PAGES_LOW, PAGES_HIGH, "pages");
    else if (key === "status") next.status = statusField(raw);
    else throw new LexError("BAD_ARG", key);
    touched += 1;
  }
  if (touched === 0) throw new LexError("BAD_ARG", "empty patch");
  return next;
}

module.exports = { STATUSES, createBook, patchBook, renderBook, statusField, genreField };
