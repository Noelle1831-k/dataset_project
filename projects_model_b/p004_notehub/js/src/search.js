"use strict";
// Predicate filtering, deterministic ordering and top-K ranking.
const domain = require("./domain");
const lexer = require("./lexer");
const FILTER_KEYS = [
  "lang", "status", "topic", "tag", "min_score", "max_score",
  "sort", "order", "limit",
];
const SORT_FIELDS = ["id", "title", "score", "rev"];
const ORDERS = ["asc", "desc"];

function matches(note, fields) {
  if (fields.lang !== undefined && note.lang !== fields.lang) return false;
  if (fields.status !== undefined && note.status !== fields.status) return false;
  if (fields.topic !== undefined && note.topic !== fields.topic) return false;
  if (fields.tag !== undefined && note.tag !== fields.tag) return false;
  return true;
}

function comparePrimary(left, right, key) {
  let a = left[key];
  let b = right[key];
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

function ordered(notes, sortKey, order) {
  return notes.slice().sort((left, right) => {
    const primary = comparePrimary(left, right, sortKey === "id" ? "id" : sortKey);
    if (primary === 0) return left.id - right.id;
    return order === "desc" ? -primary : primary;
  });
}

function applyFilter(registry, fields) {
  if (!lexer.checkKeys(fields, FILTER_KEYS)) return { ok: false, code: "ARG" };
  for (const key of ["lang", "status", "topic", "tag"]) {
    if (fields[key] !== undefined) {
      const read = lexer.textField(fields, key);
      if (!read.ok) return read;
    }
  }
  if (fields.lang !== undefined && !domain.isLang(fields.lang)) {
    return { ok: false, code: "ARG" };
  }
  if (fields.status !== undefined && !domain.isStatus(fields.status)) {
    return { ok: false, code: "ARG" };
  }
  const low = lexer.intField(fields, "min_score", 0, 100, false, 0);
  const high = lexer.intField(fields, "max_score", 0, 100, false, 100);
  const limit = lexer.intField(fields, "limit", 1, 100, false, 100);
  const failed = [low, high, limit].find((result) => !result.ok);
  if (failed) return failed;
  if (low.value > high.value) return { ok: false, code: "RANGE" };
  const sortKey = fields.sort === undefined ? "score" : fields.sort;
  const order = fields.order === undefined ? "desc" : fields.order;
  if (!SORT_FIELDS.includes(sortKey) || !ORDERS.includes(order)) {
    return { ok: false, code: "ARG" };
  }
  const selected = registry.allNotes().filter((note) =>
    matches(note, fields) && low.value <= note.score && note.score <= high.value
  );
  const total = selected.length;
  const shown = ordered(selected, sortKey, order).slice(0, limit.value);
  const lines = [`RESULT count=${shown.length} total=${total}`];
  for (const note of shown) lines.push(domain.noteLine(note));
  return { ok: true, lines };
}

function leaderboard(registry, fields) {
  if (!lexer.checkKeys(fields, ["n", "lang", "topic", "status"])) {
    return { ok: false, code: "ARG" };
  }
  const count = lexer.intField(fields, "n", 1, 20, false, 5);
  if (!count.ok) return count;
  for (const key of ["lang", "status", "topic"]) {
    if (fields[key] !== undefined) {
      const read = lexer.textField(fields, key);
      if (!read.ok) return read;
    }
  }
  if (fields.lang !== undefined && !domain.isLang(fields.lang)) {
    return { ok: false, code: "ARG" };
  }
  if (fields.status !== undefined && !domain.isStatus(fields.status)) {
    return { ok: false, code: "ARG" };
  }
  const selected = registry.allNotes().filter((note) => matches(note, fields));
  const ranked = ordered(selected, "score", "desc");
  const lines = [];
  for (let pos = 0; pos < ranked.length && pos < count.value; pos += 1) {
    const note = ranked[pos];
    lines.push(`RANK pos=${pos + 1} id=${note.id} score=${note.score} ` +
      `title=${note.title} lang=${note.lang}`);
  }
  lines.push(`TOTAL n=${selected.length}`);
  return { ok: true, lines };
}

module.exports = { applyFilter, leaderboard, ordered };
