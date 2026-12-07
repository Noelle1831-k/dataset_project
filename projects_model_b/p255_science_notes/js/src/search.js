"use strict";

const domain = require("./domain");
const lex = require("./lexer");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function resolveSelector(args, key, fallback) {
  const raw = args[key] === undefined ? fallback : args[key];
  if (raw === "*") return raw;
  return lex.asToken(args, key, fallback);
}

function matching(repo, book, kind, tag, minimum, maximum) {
  const found = [];
  repo.notes.forEach((note) => {
    if (book !== "*" && note.book !== book) return;
    if (kind !== "*" && note.kind !== kind) return;
    if (tag !== "*" && !note.tags.includes(tag)) return;
    if (note.words < minimum || note.words > maximum) return;
    found.push(note);
  });
  return found;
}

function orderNotes(notes, sortKey) {
  const rows = notes.slice();
  rows.sort((left, right) => {
    if (sortKey === "words_asc" && left.words !== right.words) return left.words - right.words;
    if (sortKey === "words_desc" && left.words !== right.words) return right.words - left.words;
    if (sortKey === "score_desc") {
      const delta = domain.noteScore(right) - domain.noteScore(left);
      if (delta !== 0) return delta;
    }
    return compareText(left.nid, right.nid);
  });
  return rows;
}

function renderNote(note) {
  return `NOTE nid=${note.nid} book=${note.book} kind=${note.kind} words=${note.words} ` +
    `tags=${domain.formatTags(note.tags)} bookmark=${note.bookmark} highlight=${note.highlight} ` +
    `score=${domain.noteScore(note)}`;
}

function queryFilter(repo, args) {
  lex.allowKeys(args, ["mode", "book", "kind", "tag", "minwords", "maxwords", "sort", "limit"]);
  const book = resolveSelector(args, "book", "*");
  const kind = lex.asEnum(args, "kind", ["*", ...domain.KINDS], "*");
  const tag = resolveSelector(args, "tag", "*");
  const minimum = lex.asInt(args, "minwords", 0, 0, 250000);
  const maximum = lex.asInt(args, "maxwords", 250000, 0, 250000);
  if (minimum > maximum) throw lex.inputFault("RANGE");
  const sortKey = lex.asEnum(args, "sort", domain.SORTS, "nid_asc");
  const limit = lex.asInt(args, "limit", 10, 0, 1000);
  if (book !== "*" && repo.findBook(book) === undefined) throw lex.inputFault("NOT_FOUND");
  const found = orderNotes(matching(repo, book, kind, tag, minimum, maximum), sortKey);
  const shown = found.slice(0, limit);
  const lines = [`RESULT mode=filter count=${shown.length} total=${found.length}`];
  shown.forEach((item) => lines.push(renderNote(item)));
  return lines;
}

function queryTop(repo, args) {
  lex.allowKeys(args, ["mode", "book", "kind", "limit"]);
  const book = resolveSelector(args, "book", "*");
  const kind = lex.asEnum(args, "kind", ["*", ...domain.KINDS], "*");
  const limit = lex.asInt(args, "limit", 5, 0, 1000);
  if (book !== "*" && repo.findBook(book) === undefined) throw lex.inputFault("NOT_FOUND");
  const found = orderNotes(matching(repo, book, kind, "*", 0, 250000), "score_desc");
  const shown = found.slice(0, limit);
  const lines = [`RESULT mode=top count=${shown.length} total=${found.length}`];
  shown.forEach((item, index) => {
    lines.push(`RANK rank=${index + 1} nid=${item.nid} book=${item.book} ` +
      `score=${domain.noteScore(item)} words=${item.words}`);
  });
  return lines;
}

module.exports = { queryFilter, queryTop, matching, orderNotes };
