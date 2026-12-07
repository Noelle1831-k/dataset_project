"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function parseChords(tokens) {
  const chords = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const chord = parser.parseChord(tokens[i]);
    if (chord === null) {
      return null;
    }
    chords.push(chord);
  }
  return chords;
}

function executeLoad(store, hist, args) {
  if (args.length < 5) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.validId(tid)) {
    return ["ERR ID"];
  }
  const keyRoot = parser.parseNote(args[1]);
  if (keyRoot < 0) {
    return ["ERR KEY"];
  }
  const mode = args[2];
  if (mode !== "maj" && mode !== "min") {
    return ["ERR KEY"];
  }
  const tempo = parser.parseIntStrict(args[3]);
  if (tempo === null) {
    return ["ERR ARG"];
  }
  if (tempo < 40 || tempo > 240) {
    return ["ERR TEMPO"];
  }
  const chords = parseChords(args.slice(4));
  if (chords === null) {
    return ["ERR CHORD"];
  }
  if (chords.length > storeModule.MAX_CHORDS) {
    return ["ERR CAPACITY"];
  }
  const existing = store.get(tid);
  if (existing === null && store.count() >= storeModule.MAX_TRACKS) {
    return ["ERR CAPACITY"];
  }
  hist.record(tid, existing === null ? null : existing.clone());
  const track = new storeModule.Track(tid, keyRoot, mode, tempo, chords);
  store.put(track);
  return ["OK LOAD " + tid + " " + track.length()];
}

function executeAppend(store, hist, args) {
  if (args.length < 2) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.validId(tid)) {
    return ["ERR ID"];
  }
  const track = store.get(tid);
  if (track === null) {
    return ["ERR ID"];
  }
  const chords = parseChords(args.slice(1));
  if (chords === null) {
    return ["ERR CHORD"];
  }
  if (track.length() + chords.length > storeModule.MAX_CHORDS) {
    return ["ERR CAPACITY"];
  }
  hist.record(tid, track.clone());
  for (let i = 0; i < chords.length; i += 1) {
    track.chords.push(chords[i]);
  }
  return ["OK APPEND " + tid + " " + track.length()];
}

function executeSet(store, hist, args) {
  if (args.length < 3) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.validId(tid)) {
    return ["ERR ID"];
  }
  const index = parser.parseIntStrict(args[1]);
  if (index === null) {
    return ["ERR ARG"];
  }
  const track = store.get(tid);
  if (track === null) {
    return ["ERR ID"];
  }
  if (index < 0 || index >= track.length()) {
    return ["ERR RANGE"];
  }
  const chord = parser.parseChord(args[2]);
  if (chord === null) {
    return ["ERR CHORD"];
  }
  hist.record(tid, track.clone());
  track.chords[index] = chord;
  return ["OK SET " + tid + " " + index + " " + parser.canonicalChord(chord)];
}

function executeDel(store, hist, args) {
  if (args.length < 3) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.validId(tid)) {
    return ["ERR ID"];
  }
  const lo = parser.parseIntStrict(args[1]);
  const hi = parser.parseIntStrict(args[2]);
  if (lo === null || hi === null) {
    return ["ERR ARG"];
  }
  const track = store.get(tid);
  if (track === null) {
    return ["ERR ID"];
  }
  if (lo < 0 || lo > hi || hi >= track.length()) {
    return ["ERR RANGE"];
  }
  const remaining = track.length() - (hi - lo + 1);
  if (remaining < 1) {
    return ["ERR EMPTY"];
  }
  hist.record(tid, track.clone());
  track.chords.splice(lo, hi - lo + 1);
  return ["OK DEL " + tid + " " + (hi - lo + 1) + " " + track.length()];
}

module.exports = {
  executeLoad: executeLoad,
  executeAppend: executeAppend,
  executeSet: executeSet,
  executeDel: executeDel,
};
