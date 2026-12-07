"use strict";

const { ProtocolError } = require("./lexer");

const VISIBILITIES = ["private", "shared"];
const SORT_KEYS = ["words", "title", "id"];
const WORDS_MAX = 100000;
const TAGS_LIMIT = 6;
const NAME_RE = /^[a-z0-9_-]{1,40}$/;
const TITLE_RE = /^[A-Za-z0-9_-]{1,40}$/;
const TAG_RE = /^[a-z0-9_-]{1,12}$/;

function createNotebook(id, name, visibility) {
  return { id, name, visibility, notes: [] };
}

function createNote(id, nb, title, tags, words, pinned, rev) {
  return {
    id,
    nb,
    title,
    tags: tags.slice(),
    words,
    pinned,
    rev: rev === undefined ? 1 : rev,
  };
}

function copyNote(note) {
  return createNote(note.id, note.nb, note.title, note.tags, note.words,
    note.pinned, note.rev);
}

function canonicalTags(tags) {
  return tags.length ? tags.join(",") : "-";
}

function noteRow(note) {
  return `N ${note.id} ${note.title} ${canonicalTags(note.tags)} ${note.words} ${note.pinned}`;
}

function noteDetail(note) {
  return `title=${note.title} tags=${canonicalTags(note.tags)} words=${note.words} pinned=${note.pinned}`;
}

function checkName(value) {
  if (!NAME_RE.test(value)) {
    throw new ProtocolError("VALUE");
  }
  return value;
}

function checkTitle(value) {
  if (!TITLE_RE.test(value)) {
    throw new ProtocolError("VALUE");
  }
  return value;
}

function checkVisibility(value) {
  if (!VISIBILITIES.includes(value)) {
    throw new ProtocolError("VALUE");
  }
  return value;
}

function parseTags(raw) {
  if (raw === "-") {
    return [];
  }
  const parts = raw.split(",");
  if (parts.length > TAGS_LIMIT) {
    throw new ProtocolError("ARGS");
  }
  const kept = [];
  for (const part of parts) {
    if (!TAG_RE.test(part)) {
      throw new ProtocolError("VALUE");
    }
    kept.push(part);
  }
  const unique = Array.from(new Set(kept));
  unique.sort();
  return unique;
}

function checkWords(value) {
  if (value < 0 || value > WORDS_MAX) {
    throw new ProtocolError("VALUE");
  }
  return value;
}

function checkPinned(value) {
  if (value !== 0 && value !== 1) {
    throw new ProtocolError("VALUE");
  }
  return value;
}

function lowerMedian(values) {
  if (!values.length) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

module.exports = {
  VISIBILITIES,
  SORT_KEYS,
  WORDS_MAX,
  TAGS_LIMIT,
  NAME_RE,
  TAG_RE,
  createNotebook,
  createNote,
  copyNote,
  canonicalTags,
  noteRow,
  noteDetail,
  checkName,
  checkTitle,
  checkVisibility,
  parseTags,
  checkWords,
  checkPinned,
  lowerMedian,
};
