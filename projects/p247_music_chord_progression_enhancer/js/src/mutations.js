"use strict";

// State transitions for LOAD / ADD / SET / DEL plus invariant checks.

const parser = require("./parser");
const storeModule = require("./store");

function fail(code) {
  return [code];
}

function opLoad(store, hist, args) {
  if (args.length !== 4) {
    return fail("ERR SYNTAX");
  }
  const pid = args[0];
  const key = args[1];
  const mode = args[2];
  const chordText = args[3];
  if (!parser.validId(pid)) {
    return fail("ERR ID");
  }
  if (parser.parseKey(key) === null) {
    return fail("ERR KEY");
  }
  if (parser.parseMode(mode) === null) {
    return fail("ERR MODE");
  }
  const chords = parser.splitChords(chordText);
  if (chords === null) {
    return fail("ERR CHORD");
  }
  if (chords.length > storeModule.MAX_CHORDS) {
    return fail("ERR LIMIT");
  }
  if (store.exists(pid)) {
    return fail("ERR DUP_ID");
  }
  if (store.count() >= storeModule.MAX_PROGS) {
    return fail("ERR LIMIT");
  }
  hist.recordLoad(pid);
  store.create(pid, key, mode, chords);
  return ["OK LOAD " + pid + " " + String(chords.length)];
}

function opAdd(store, hist, args) {
  if (args.length !== 3) {
    return fail("ERR SYNTAX");
  }
  const pid = args[0];
  const posText = args[1];
  if (!parser.validId(pid)) {
    return fail("ERR ID");
  }
  const prog = store.get(pid);
  if (prog === null) {
    return fail("ERR NO_PROGRESSION");
  }
  const pos = parser.parseInteger(posText);
  if (pos === null) {
    return fail("ERR ARG");
  }
  const ch = parser.parseChord(args[2]);
  if (ch === null) {
    return fail("ERR CHORD");
  }
  const n = prog.chords.length;
  if (pos < 1 || pos > n + 1) {
    return fail("ERR RANGE");
  }
  if (n >= storeModule.MAX_CHORDS) {
    return fail("ERR LIMIT");
  }
  hist.recordEdit(pid, prog.chords);
  prog.chords.splice(pos - 1, 0, ch);
  return ["OK ADD " + pid + " " + String(pos) + " " + String(n + 1)];
}

function opSet(store, hist, args) {
  if (args.length !== 3) {
    return fail("ERR SYNTAX");
  }
  const pid = args[0];
  const posText = args[1];
  if (!parser.validId(pid)) {
    return fail("ERR ID");
  }
  const prog = store.get(pid);
  if (prog === null) {
    return fail("ERR NO_PROGRESSION");
  }
  const pos = parser.parseInteger(posText);
  if (pos === null) {
    return fail("ERR ARG");
  }
  const ch = parser.parseChord(args[2]);
  if (ch === null) {
    return fail("ERR CHORD");
  }
  const n = prog.chords.length;
  if (pos < 1 || pos > n) {
    return fail("ERR RANGE");
  }
  hist.recordEdit(pid, prog.chords);
  prog.chords[pos - 1] = ch;
  return ["OK SET " + pid + " " + String(pos) + " " + parser.renderChord(ch)];
}

function opDel(store, hist, args) {
  if (args.length !== 2) {
    return fail("ERR SYNTAX");
  }
  const pid = args[0];
  const posText = args[1];
  if (!parser.validId(pid)) {
    return fail("ERR ID");
  }
  const prog = store.get(pid);
  if (prog === null) {
    return fail("ERR NO_PROGRESSION");
  }
  const pos = parser.parseInteger(posText);
  if (pos === null) {
    return fail("ERR ARG");
  }
  const n = prog.chords.length;
  if (pos < 1 || pos > n) {
    return fail("ERR RANGE");
  }
  hist.recordEdit(pid, prog.chords);
  prog.chords.splice(pos - 1, 1);
  return ["OK DEL " + pid + " " + String(n - 1)];
}

module.exports = {
  fail: fail,
  opLoad: opLoad,
  opAdd: opAdd,
  opSet: opSet,
  opDel: opDel,
};
