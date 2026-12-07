"use strict";

const history = require("./history");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function opBook(vault, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const bid = tokens[1];
  const name = tokens[2];
  if (!parser.validId(bid) || !parser.validText(name)) {
    return "ERR ARG";
  }
  if (vault.books.has(bid)) {
    return "ERR DUP_BOOK";
  }
  vault.addBook(bid, name);
  history.record(vault, history.KIND_BOOK, "", bid);
  return "OK BOOK " + bid + " " + vault.books.size;
}

function opAdd(vault, tokens) {
  if (tokens.length !== 5) {
    return "ERR ARG";
  }
  const nid = tokens[1];
  const bid = tokens[2];
  const prio = parser.parsePrio(tokens[3]);
  const body = tokens[4];
  if (!parser.validId(nid) || !parser.validId(bid)) {
    return "ERR ARG";
  }
  if (prio === null) {
    return "ERR RANGE";
  }
  if (!parser.validText(body)) {
    return "ERR ARG";
  }
  if (!vault.books.has(bid)) {
    return "ERR NO_BOOK";
  }
  if (vault.notes.has(nid)) {
    return "ERR DUP_NOTE";
  }
  const note = vault.addNote(nid, bid, prio, body);
  history.record(vault, history.KIND_ADD, nid, bid);
  return "OK ADD " + nid + " " + bid + " " + ranking.noteScore(vault, note);
}

function opEdit(vault, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARG";
  }
  const nid = tokens[1];
  const prio = parser.parsePrio(tokens[2]);
  const body = tokens[3];
  if (!parser.validId(nid)) {
    return "ERR ARG";
  }
  if (prio === null) {
    return "ERR RANGE";
  }
  if (!parser.validText(body)) {
    return "ERR ARG";
  }
  const note = vault.notes.get(nid);
  if (note === undefined || note.deleted) {
    return "ERR NO_NOTE";
  }
  history.record(vault, history.KIND_EDIT, nid, note.book, note.prio, note.rev, note.body);
  note.prio = prio;
  note.rev += 1;
  note.body = store.scramble(body, note.book, nid);
  return "OK EDIT " + nid + " " + note.rev + " " + ranking.noteScore(vault, note);
}

function opDel(vault, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG";
  }
  const nid = tokens[1];
  if (!parser.validId(nid)) {
    return "ERR ARG";
  }
  const note = vault.notes.get(nid);
  if (note === undefined || note.deleted) {
    return "ERR NO_NOTE";
  }
  history.record(vault, history.KIND_DEL, nid, note.book);
  note.deleted = true;
  return "OK DEL " + nid + " " + vault.activeCount();
}

module.exports = { opBook, opAdd, opEdit, opDel };
