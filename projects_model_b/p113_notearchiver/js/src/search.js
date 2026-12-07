"use strict";

const SORT_KEYS = ["id", "words", "title", "rev"];
const ORDERS = ["asc", "desc"];
const MAX_LIMIT = 500;

function createQuery() {
  return {
    book: null,
    status: null,
    tags: [],
    minWords: 0,
    maxWords: 1000000,
    sort: "id",
    order: "asc",
    limit: 50,
  };
}

function matches(note, query) {
  if (query.book !== null && note.book !== query.book) {
    return false;
  }
  if (query.status !== null && note.status !== query.status) {
    return false;
  }
  if (note.words < query.minWords || note.words > query.maxWords) {
    return false;
  }
  for (let i = 0; i < query.tags.length; i += 1) {
    if (note.tags.indexOf(query.tags[i]) < 0) {
      return false;
    }
  }
  return true;
}

function scanNotes(notes, query) {
  return notes.filter((note) => matches(note, query));
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function selectField(name) {
  if (name === "words") {
    return (note) => note.words;
  }
  if (name === "title") {
    return (note) => note.title;
  }
  if (name === "rev") {
    return (note) => note.rev;
  }
  return (note) => note.nid;
}

function orderNotes(notes, sortKey, descending) {
  const base = notes.slice().sort((a, b) => compareText(a.nid, b.nid));
  if (sortKey === "id") {
    base.sort((a, b) => (descending
      ? compareText(b.nid, a.nid) : compareText(a.nid, b.nid)));
    return base;
  }
  const pick = selectField(sortKey);
  base.sort((a, b) => {
    const left = pick(a);
    const right = pick(b);
    const result = left < right ? -1 : (left > right ? 1 : 0);
    return descending ? -result : result;
  });
  return base;
}

function rankNotes(notes, count) {
  const ordered = notes.slice().sort((a, b) => compareText(a.nid, b.nid));
  ordered.sort((a, b) => b.words - a.words);
  return ordered.slice(0, count);
}

module.exports = {
  MAX_LIMIT,
  ORDERS,
  SORT_KEYS,
  createQuery,
  matches,
  orderNotes,
  rankNotes,
  scanNotes,
};
