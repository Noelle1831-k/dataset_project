"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function matches(vault, note, bid, token) {
  if (note.deleted) {
    return false;
  }
  if (bid !== "*" && note.book !== bid) {
    return false;
  }
  if (token === "-") {
    return true;
  }
  return parser.contains(store.unscramble(note.body, note.book, note.nid), token);
}

function collect(vault, bid, token) {
  const hits = [];
  for (const note of vault.notes.values()) {
    if (matches(vault, note, bid, token)) {
      hits.push(note);
    }
  }
  return ranking.sortedNotes(vault, hits);
}

function opFind(vault, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const bid = tokens[1];
  const token = tokens[2];
  if (bid !== "*" && !parser.validId(bid)) {
    return ["ERR ARG"];
  }
  if (bid !== "*" && !vault.books.has(bid)) {
    return ["ERR NO_BOOK"];
  }
  if (token !== "-" && !parser.validText(token)) {
    return ["ERR ARG"];
  }
  const hits = collect(vault, bid, token);
  const lines = ["RESULT " + hits.length];
  for (const note of hits) {
    lines.push(ranking.formatRow(vault, note));
  }
  return lines;
}

module.exports = { matches, collect, opFind };
