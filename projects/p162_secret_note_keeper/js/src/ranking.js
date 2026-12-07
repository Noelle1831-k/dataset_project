"use strict";

const parser = require("./parser");
const store = require("./store");

function noteScore(vault, note) {
  return note.prio * 1000 + note.body.length * 2 + note.rev * 11 + vault.seqOfBook(note.book) * 5;
}

function sortedNotes(vault, notes) {
  const arr = notes.slice();
  arr.sort((left, right) => {
    const a = noteScore(vault, left);
    const b = noteScore(vault, right);
    if (a !== b) {
      return b - a;
    }
    if (left.nid < right.nid) {
      return -1;
    }
    if (left.nid > right.nid) {
      return 1;
    }
    return 0;
  });
  return arr;
}

function formatRow(vault, note) {
  const plain = store.unscramble(note.body, note.book, note.nid);
  return "N " + note.nid + " " + note.book + " " + note.prio + " " + note.rev + " " +
    note.size() + " " + noteScore(vault, note) + " " + plain;
}

function opRank(vault, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const k = parser.parseRank(tokens[1]);
  if (k === null) {
    return ["ERR RANGE"];
  }
  const ranked = sortedNotes(vault, vault.activeNotes());
  const taken = Math.min(k, ranked.length);
  const lines = ["RANKED " + k + " " + taken];
  let i = 0;
  while (i < taken) {
    lines.push(formatRow(vault, ranked[i]));
    i += 1;
  }
  return lines;
}

module.exports = { noteScore, sortedNotes, formatRow, opRank };
