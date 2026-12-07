"use strict";

const ACTIVE = "ACTIVE";
const ARCHIVED = "ARCHIVED";
const STATUSES = [ACTIVE, ARCHIVED];
const MAX_WORDS = 1000000;

function createNote(nid, book, title, words, tags, status, rev) {
  return { nid, book, title, words, status, tags, rev };
}

function buildNote(nid, book, title, words, tags) {
  return createNote(nid, book, title, words, tags.slice(), ACTIVE, 1);
}

function cloneNote(note) {
  return createNote(note.nid, note.book, note.title, note.words,
    note.tags.slice(), note.status, note.rev);
}

function tagText(note) {
  return note.tags.length > 0 ? note.tags.join(",") : "-";
}

function noteLine(note) {
  return "NOTE id=" + note.nid + " book=" + note.book + " title=" + note.title
    + " words=" + note.words + " status=" + note.status
    + " tags=" + tagText(note) + " rev=" + note.rev;
}

function statusOf(text) {
  if (typeof text !== "string") {
    return null;
  }
  const upper = text.toUpperCase();
  return STATUSES.indexOf(upper) >= 0 ? upper : null;
}

module.exports = {
  ACTIVE,
  ARCHIVED,
  STATUSES,
  MAX_WORDS,
  buildNote,
  cloneNote,
  createNote,
  noteLine,
  statusOf,
  tagText,
};
