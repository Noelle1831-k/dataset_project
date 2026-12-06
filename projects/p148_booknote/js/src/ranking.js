"use strict";

const parser = require("./parser");

function compareNotes(left, right) {
  const leftScore = parser.noteScore(left.chapter, left.kind, left.words);
  const rightScore = parser.noteScore(right.chapter, right.kind, right.words);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.nid < right.nid) {
    return -1;
  }
  if (left.nid > right.nid) {
    return 1;
  }
  return 0;
}

function rankNotes(store, bid, k) {
  if (store.getBook(bid) === undefined) {
    return ["ERR NO_BOOK"];
  }
  const notes = store.notesOf(bid);
  notes.sort(compareNotes);
  const out = [];
  let emitted = 0;
  for (let i = 0; i < notes.length; i += 1) {
    if (emitted >= k) {
      break;
    }
    emitted += 1;
    const note = notes[i];
    const score = parser.noteScore(note.chapter, note.kind, note.words);
    out.push("RANK " + String(emitted) + " " + note.nid + " " + String(score));
  }
  out.push("END " + String(emitted));
  return out;
}

function bookTotals(store) {
  const totals = new Map();
  for (let i = 0; i < store.bookOrder.length; i += 1) {
    totals.set(store.bookOrder[i], 0);
  }
  for (let i = 0; i < store.noteOrder.length; i += 1) {
    const note = store.notes.get(store.noteOrder[i]);
    if (totals.has(note.bid)) {
      totals.set(note.bid, totals.get(note.bid) + note.words);
    }
  }
  return totals;
}

function topBooks(store, k) {
  const totals = bookTotals(store);
  const rows = [];
  for (let i = 0; i < store.bookOrder.length; i += 1) {
    const bid = store.bookOrder[i];
    rows.push({ bid: bid, total: totals.get(bid) });
  }
  rows.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    if (left.bid < right.bid) {
      return -1;
    }
    if (left.bid > right.bid) {
      return 1;
    }
    return 0;
  });
  const out = [];
  let emitted = 0;
  for (let i = 0; i < rows.length; i += 1) {
    if (emitted >= k) {
      break;
    }
    emitted += 1;
    out.push("TOPS " + String(emitted) + " " + rows[i].bid + " " + String(rows[i].total));
  }
  out.push("END " + String(emitted));
  return out;
}

module.exports = { compareNotes, rankNotes, bookTotals, topBooks };
