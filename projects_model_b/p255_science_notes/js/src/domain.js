"use strict";

const KINDS = ["text", "image", "diagram"];
const SORTS = ["nid_asc", "words_asc", "words_desc", "score_desc"];
const BONUS = { text: 5, image: 3, diagram: 1 };
const MAX_WORDS = 250000;
const MAX_TAGS = 4;

function domainFault(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function isWord(value, limit) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) return false;
  return /^[A-Za-z][A-Za-z0-9_-]*$/.test(value);
}

function makeBook(book, subject, title) {
  if (!isWord(book, 16) || !isWord(subject, 24) || !isWord(title, 24)) {
    throw domainFault("BAD_ARG");
  }
  return { book, subject, title };
}

function makeNote(nid, book, kind, words, tags, bookmark, highlight) {
  if (!isWord(nid, 16) || !KINDS.includes(kind)) throw domainFault("BAD_ARG");
  if (!Number.isInteger(words) || words < 0 || words > MAX_WORDS) throw domainFault("BAD_ARG");
  if (bookmark !== 0 && bookmark !== 1) throw domainFault("BAD_ARG");
  if (highlight !== 0 && highlight !== 1) throw domainFault("BAD_ARG");
  if (!Array.isArray(tags) || tags.length > MAX_TAGS) throw domainFault("BAD_ARG");
  return { nid, book, kind, words, tags: tags.slice(), bookmark, highlight };
}

function parseTags(raw) {
  if (raw === "-") return [];
  const values = raw.split(",");
  if (values.length > MAX_TAGS) throw domainFault("BAD_ARG");
  const seen = new Set();
  values.forEach((value) => {
    if (!isWord(value, 12) || seen.has(value)) throw domainFault("BAD_ARG");
    seen.add(value);
  });
  return values;
}

function noteScore(note) {
  return note.words * 10 + note.bookmark * 40 + note.highlight * 25 + BONUS[note.kind];
}

function formatTags(tags) {
  return tags.length > 0 ? tags.join(",") : "-";
}

function cloneNote(note) {
  return Object.assign({}, note, { tags: note.tags.slice() });
}

module.exports = {
  KINDS, SORTS, MAX_WORDS, MAX_TAGS, isWord, makeBook, makeNote,
  parseTags, noteScore, formatTags, cloneNote, domainFault,
};
