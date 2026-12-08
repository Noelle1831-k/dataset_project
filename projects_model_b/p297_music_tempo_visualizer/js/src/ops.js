"use strict";

const { LexError, parseIntStrict, isTrackId } = require("./lexer");
const { createTrack, barInRange, tempoInRange, validStyle } = require("./domain");

function createOperationEngine(registry, journal) {
  function load(args) {
    if (!isTrackId(args.id)) throw new LexError("BAD_ARG", "bad id");
    const base = parseIntStrict(args.bpm, 40, 240);
    const bars = parseIntStrict(args.bars, 4, 32);
    if (!validStyle(args.style)) throw new LexError("BAD_ARG", "bad style");
    const track = createTrack(args.id, base, bars, args.style);
    if (!registry.add(track)) throw new LexError("DUPLICATE", "track exists");
    return `LOAD id=${args.id} bars=${bars} base=${base} style=${args.style}`;
  }

  function setTempo(args) {
    const track = registry.get(args.id);
    if (track === undefined) throw new LexError("NOT_FOUND", "missing track");
    const bar = parseIntStrict(args.bar, 0, 31);
    const value = parseIntStrict(args.bpm, 20, 300);
    if (!barInRange(track, bar) || !tempoInRange(value)) {
      throw new LexError("BAD_ARG", "bar range");
    }
    const oldValue = track.setValue(bar, value);
    journal.record(track.trackId, bar, oldValue);
    return `SET id=${track.trackId} bar=${bar} old=${oldValue} new=${value}`;
  }

  function rollback(args) {
    const track = registry.get(args.id);
    if (track === undefined) throw new LexError("NOT_FOUND", "missing track");
    const entry = journal.pop(track.trackId);
    if (entry === undefined) throw new LexError("EMPTY", "no undo");
    track.values[entry.bar] = entry.oldValue;
    return `ROLLBACK id=${track.trackId} bar=${entry.bar} bpm=${entry.oldValue}`;
  }

  return { load, setTempo, rollback };
}

module.exports = { createOperationEngine };
