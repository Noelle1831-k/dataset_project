"use strict";

const { LexError, SORT_KEYS, parseInteger, parsePairs } = require("./lexer");
const { statusField } = require("./domain");

const SEARCH_KEYS = ["q", "genre", "year_min", "year_max", "rating_min", "rating_max",
  "pages_min", "pages_max", "status", "sort", "limit"];

function parseQuery(tokens) {
  const pairs = parsePairs(tokens, SEARCH_KEYS);
  const query = {};
  if (pairs.q !== undefined) {
    const text = pairs.q.trim().toLowerCase();
    if (!text || text.length > 120) throw new LexError("BAD_ARG", "q");
    query.q = text;
  }
  if (pairs.genre !== undefined) {
    const genre = pairs.genre.trim().toLowerCase();
    if (!genre) throw new LexError("BAD_ARG", "genre");
    query.genre = genre;
  }
  if (pairs.status !== undefined) query.status = statusField(pairs.status);
  if (pairs.sort !== undefined) {
    const mode = pairs.sort.trim().toLowerCase();
    if (!SORT_KEYS.includes(mode)) throw new LexError("BAD_ARG", "sort");
    query.sort = mode;
  }
  if (pairs.limit !== undefined) query.limit = parseInteger(pairs.limit, 1, 1000, "limit");
  for (const band of [["year", 0, 9999], ["rating", 0, 1000], ["pages", 0, 100000]]) {
    const base = band[0];
    const lowKey = base + "_min";
    const highKey = base + "_max";
    if (pairs[lowKey] !== undefined) query[lowKey] = parseInteger(pairs[lowKey], band[1], band[2], lowKey);
    if (pairs[highKey] !== undefined) query[highKey] = parseInteger(pairs[highKey], band[1], band[2], highKey);
    if (query[lowKey] !== undefined && query[highKey] !== undefined && query[lowKey] > query[highKey]) {
      throw new LexError("RANGE", base);
    }
  }
  return query;
}

function matches(book, query) {
  if (query.q !== undefined) {
    const haystack = [book.title, book.author, book.keywords.join(" ")].join(" ").toLowerCase();
    if (!haystack.includes(query.q)) return false;
  }
  if (query.genre !== undefined && book.genre !== query.genre) return false;
  if (query.status !== undefined && book.status !== query.status) return false;
  if (query.year_min !== undefined && book.year < query.year_min) return false;
  if (query.year_max !== undefined && book.year > query.year_max) return false;
  if (query.rating_min !== undefined && book.rating < query.rating_min) return false;
  if (query.rating_max !== undefined && book.rating > query.rating_max) return false;
  if (query.pages_min !== undefined && book.pages < query.pages_min) return false;
  if (query.pages_max !== undefined && book.pages > query.pages_max) return false;
  return true;
}

function sortKey(book, mode) {
  const title = book.title.toLowerCase();
  if (mode === "rating_asc") return [book.rating, title, book.bid];
  if (mode === "year_desc") return [-book.year, title, book.bid];
  if (mode === "year_asc") return [book.year, title, book.bid];
  if (mode === "title_asc") return [title, book.bid];
  if (mode === "pages_asc") return [book.pages, title, book.bid];
  return [-book.rating, title, book.bid];
}

function compareKeys(left, right) {
  for (let i = 0; i < left.length; i += 1) {
    if (left[i] < right[i]) return -1;
    if (left[i] > right[i]) return 1;
  }
  return 0;
}

function runSearch(repo, tokens) {
  const query = parseQuery(tokens);
  const mode = query.sort || "rating_desc";
  const limit = query.limit === undefined ? 50 : query.limit;
  const hits = repo.allBooks().filter((book) => matches(book, query));
  hits.sort((a, b) => compareKeys(sortKey(a, mode), sortKey(b, mode)));
  const rows = hits.slice(0, limit);
  return ["OK " + rows.length].concat(rows.map((book) => renderRow(book)));
}

function renderRow(book) {
  const kw = book.keywords.length ? book.keywords.join(";") : "-";
  return [book.bid, book.title, book.author, String(book.year), book.genre, kw,
    String(book.rating), String(book.pages), book.status].join("|");
}

function runLeaderboard(repo, tokens) {
  const pairs = parsePairs(tokens, ["k", "genre"]);
  if (pairs.k === undefined) throw new LexError("BAD_ARG", "k");
  const size = parseInteger(pairs.k, 1, 100, "k");
  const genre = pairs.genre === undefined ? "" : pairs.genre.trim().toLowerCase();
  if (pairs.genre !== undefined && !genre) throw new LexError("BAD_ARG", "genre");
  const pool = repo.allBooks().filter((book) => !genre || book.genre === genre);
  if (pool.length === 0) throw new LexError("EMPTY", "leaderboard");
  pool.sort((a, b) => compareKeys(sortKey(a, "rating_desc"), sortKey(b, "rating_desc")));
  const rows = pool.slice(0, size);
  const lines = ["OK " + rows.length];
  rows.forEach((book, index) => {
    lines.push((index + 1) + "|" + book.bid + "|" + book.rating + "|" + book.title);
  });
  return lines;
}

module.exports = { parseQuery, matches, sortKey, runSearch, runLeaderboard };
