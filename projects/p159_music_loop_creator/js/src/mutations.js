"use strict";

const { parseActive, parseIntToken, parsePattern, validId, validInstrument } = require("./parser");
const { Track } = require("./store");

function doAdd(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const trackId = args[0];
  const instrument = args[1];
  const patternToken = args[2];
  if (!validId(trackId)) {
    return "ERR ID";
  }
  if (store.has(trackId)) {
    return "ERR EXISTS";
  }
  if (store.isFull()) {
    return "ERR FULL";
  }
  if (!validInstrument(instrument)) {
    return "ERR INSTRUMENT";
  }
  const parsed = parsePattern(patternToken);
  if (parsed === null) {
    return "ERR PATTERN";
  }
  const track = new Track(trackId, instrument.toLowerCase(), patternToken, parsed.beats);
  store.put(track);
  history.pushRemove(trackId);
  return `OK ADD ${trackId} ${track.beats} ${track.bars}`;
}

function doSet(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const trackId = args[0];
  const field = args[1].toLowerCase();
  const value = args[2];
  const track = store.get(trackId);
  if (track === undefined) {
    return "ERR NOID";
  }
  const old = track.copy();
  if (field === "gain") {
    const gain = parseIntToken(value, 0, 100);
    if (gain === null) {
      return "ERR VALUE";
    }
    track.gain = gain;
  } else if (field === "active") {
    const active = parseActive(value);
    if (active === null) {
      return "ERR VALUE";
    }
    track.active = active;
  } else if (field === "instrument") {
    if (!validInstrument(value)) {
      return "ERR VALUE";
    }
    track.instrument = value.toLowerCase();
  } else if (field === "pattern") {
    const parsed = parsePattern(value);
    if (parsed === null) {
      return "ERR VALUE";
    }
    track.pattern = value;
    track.beats = parsed.beats;
    track.bars = Math.floor((parsed.beats + 3) / 4);
  } else {
    return "ERR FIELD";
  }
  history.pushRestore(old);
  return `OK SET ${trackId} ${field}`;
}

function doDel(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const trackId = args[0];
  const track = store.get(trackId);
  if (track === undefined) {
    return "ERR NOID";
  }
  store.remove(trackId);
  history.pushRestore(track);
  return `OK DEL ${trackId}`;
}

function doTempo(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const bpm = parseIntToken(args[0], 40, 300);
  if (bpm === null) {
    return "ERR RANGE";
  }
  const old = store.tempo;
  store.tempo = bpm;
  history.pushTempo(old);
  return `OK TEMPO ${bpm}`;
}

module.exports = { doAdd, doSet, doDel, doTempo };
