"use strict";

const { buildNote, buildTrack, trackBeats } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, parseId, parseIntStrict } = require("./lexer");
const { createRegistry } = require("./registry");

function fail(code) {
  throw new LexError(code);
}

function requireTrack(registry, ident) {
  const track = registry.get(ident);
  if (track === undefined) fail("NOT_FOUND");
  return track;
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(args) {
    const ident = parseId(args);
    if (!Object.prototype.hasOwnProperty.call(args, "style") ||
        !Object.prototype.hasOwnProperty.call(args, "instrument")) {
      throw new LexError("SYNTAX");
    }
    const tempo = parseIntStrict(args, "tempo", false, 120, 40, 240);
    const track = buildTrack(ident, args.style, args.instrument, tempo);
    if (registry.exists(ident)) fail("EXISTS");
    registry.create(track);
    return [`OK REGISTERED id=${ident} style=${track.style} instrument=${track.instrument} tempo=${track.tempo}`];
  }

  function append(args) {
    const ident = parseId(args);
    const track = requireTrack(registry, ident);
    if (!Object.prototype.hasOwnProperty.call(args, "note")) {
      throw new LexError("SYNTAX");
    }
    const dur = parseIntStrict(args, "dur", true, 0, 1, 8);
    const vel = parseIntStrict(args, "vel", true, 0, 1, 127);
    const note = buildNote(args.note, dur, vel);
    if (track.notes.length >= 64) fail("LIMIT");
    journal.capture(track);
    track.notes.push(note);
    return [`OK APPENDED id=${ident} index=${track.notes.length} note=${note.name} midi=${note.midi} dur=${note.dur} vel=${note.vel} beats=${trackBeats(track)}`];
  }

  function update(args) {
    const ident = parseId(args);
    const track = requireTrack(registry, ident);
    const index = parseIntStrict(args, "index", true, 0, 1, track.notes.length);
    const hasDur = Object.prototype.hasOwnProperty.call(args, "dur");
    const hasVel = Object.prototype.hasOwnProperty.call(args, "vel");
    if (!hasDur && !hasVel) throw new LexError("SYNTAX");
    const dur = hasDur ? parseIntStrict(args, "dur", false, 0, 1, 8) : null;
    const vel = hasVel ? parseIntStrict(args, "vel", false, 0, 1, 127) : null;
    const note = track.notes[index - 1];
    journal.capture(track);
    if (dur !== null) note.dur = dur;
    if (vel !== null) note.vel = vel;
    return [`OK UPDATED id=${ident} index=${index} dur=${note.dur} vel=${note.vel} beats=${trackBeats(track)}`];
  }

  function remove(args) {
    const ident = parseId(args);
    const track = requireTrack(registry, ident);
    const useAll = Object.prototype.hasOwnProperty.call(args, "all");
    const hasIndex = Object.prototype.hasOwnProperty.call(args, "index");
    if (useAll === hasIndex) throw new LexError("SYNTAX");
    let index = 0;
    if (useAll) {
      if (args.all !== "1") throw new LexError("ARG");
    } else {
      index = parseIntStrict(args, "index", true, 0, 1, track.notes.length);
    }
    journal.capture(track);
    if (useAll) {
      track.notes.length = 0;
      return [`OK REMOVED id=${ident} all notes=${track.notes.length}`];
    }
    track.notes.splice(index - 1, 1);
    return [`OK REMOVED id=${ident} index=${index} notes=${track.notes.length}`];
  }

  function rollback(args) {
    const ident = parseId(args);
    requireTrack(registry, ident);
    const restored = journal.rollback(ident);
    if (restored === null) fail("EMPTY");
    registry.replace(restored);
    return [`OK ROLLBACK id=${ident} notes=${restored.notes.length} beats=${trackBeats(restored)}`];
  }

  return { registry, journal, register, append, update, remove, rollback };
}

module.exports = { createOperationEngine, requireTrack };
