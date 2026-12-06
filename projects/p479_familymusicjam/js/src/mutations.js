"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function fieldValue(field, tok) {
  if (field === "instrument") {
    if (parser.isInstrument(tok)) {
      return { err: null, value: tok.toLowerCase() };
    }
    return { err: parser.ERR_ARG, value: null };
  }
  let low = 0;
  let high = 0;
  if (field === "muted") {
    low = 0;
    high = 1;
  } else if (field === "tempo") {
    low = 40;
    high = 240;
  } else if (field === "start") {
    low = 0;
    high = 120000;
  } else if (field === "duration") {
    low = 100;
    high = 30000;
  } else if (field === "volume") {
    low = 0;
    high = 100;
  } else {
    return { err: parser.ERR_ARG, value: null };
  }
  const val = parser.parseInteger(tok);
  if (val === null) {
    return { err: parser.ERR_ARG, value: null };
  }
  if (val < low || val > high) {
    return { err: parser.ERR_RANGE, value: null };
  }
  return { err: null, value: val };
}

function doAdd(store, hist, tokens) {
  if (tokens.length < 6 || tokens.length > 8) {
    return ["ERR " + parser.ERR_SYNTAX];
  }
  const tid = tokens[1];
  if (!parser.validId(tid)) {
    return ["ERR " + parser.ERR_ARG];
  }
  if (!parser.isInstrument(tokens[2])) {
    return ["ERR " + parser.ERR_ARG];
  }
  const tempo = parser.parseBounded(tokens[3], 40, 240);
  const start = parser.parseBounded(tokens[4], 0, 120000);
  const duration = parser.parseBounded(tokens[5], 100, 30000);
  if (tempo === null || start === null || duration === null) {
    return ["ERR " + parser.ERR_RANGE];
  }
  let volume = parser.DEFAULT_VOLUME;
  let muted = parser.DEFAULT_MUTED;
  if (tokens.length >= 7) {
    volume = parser.parseBounded(tokens[6], 0, 100);
    if (volume === null) {
      return ["ERR " + parser.ERR_RANGE];
    }
  }
  if (tokens.length >= 8) {
    muted = parser.parseBounded(tokens[7], 0, 1);
    if (muted === null) {
      return ["ERR " + parser.ERR_RANGE];
    }
  }
  if (store.get(tid) !== null) {
    return ["ERR " + parser.ERR_DUP];
  }
  const track = storeModule.makeTrack(tid, tokens[2].toLowerCase(), tempo, start, duration, volume, muted);
  store.add(track);
  hist.push({ op: "ADD", id: tid });
  return ["OK ADD " + tid];
}

function doSet(store, hist, tokens) {
  if (tokens.length !== 4) {
    return ["ERR " + parser.ERR_SYNTAX];
  }
  const tid = tokens[1];
  if (!parser.validId(tid)) {
    return ["ERR " + parser.ERR_ARG];
  }
  const field = tokens[2].toLowerCase();
  if (!parser.isField(field)) {
    return ["ERR " + parser.ERR_ARG];
  }
  const track = store.get(tid);
  if (track === null) {
    return ["ERR " + parser.ERR_MISSING];
  }
  const outcome = fieldValue(field, tokens[3]);
  if (outcome.err !== null) {
    return ["ERR " + outcome.err];
  }
  const previous = track[field];
  track[field] = outcome.value;
  hist.push({ op: "SET", id: tid, field: field, prev: previous });
  return ["OK SET " + tid];
}

function doDel(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR " + parser.ERR_SYNTAX];
  }
  const tid = tokens[1];
  if (!parser.validId(tid)) {
    return ["ERR " + parser.ERR_ARG];
  }
  const track = store.remove(tid);
  if (track === null) {
    return ["ERR " + parser.ERR_MISSING];
  }
  hist.push({ op: "DEL", id: tid, track: track });
  return ["OK DEL " + tid];
}

module.exports = { fieldValue, doAdd, doSet, doDel };
