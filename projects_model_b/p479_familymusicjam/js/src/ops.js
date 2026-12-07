"use strict";

// Journaled mutation engine: register, update, remove and rollback.

const { toInt } = require("./lexer");
const domain = require("./domain");

const FIELD_RANGES = {
  tempo: [domain.TEMPO_MIN, domain.TEMPO_MAX],
  bars: [domain.BARS_MIN, domain.BARS_MAX],
  level: [domain.LEVEL_MIN, domain.LEVEL_MAX],
};

function fail(code) {
  return { ok: false, lines: [], error: code };
}

function okay(lines) {
  return { ok: true, lines, error: null };
}

function createOperationEngine(registry, journal) {
  function register(args) {
    const tempo = toInt(args.tempo, domain.TEMPO_MIN, domain.TEMPO_MAX);
    if (tempo.error !== null) {
      return fail(tempo.error);
    }
    const bars = toInt(args.bars, domain.BARS_MIN, domain.BARS_MAX);
    if (bars.error !== null) {
      return fail(bars.error);
    }
    const level = toInt(args.level, domain.LEVEL_MIN, domain.LEVEL_MAX);
    if (level.error !== null) {
      return fail(level.error);
    }
    const built = domain.buildTrack(
      args.id, args.member, args.instrument, tempo.value, bars.value, level.value
    );
    if (built.error !== null) {
      return fail(built.error);
    }
    if (registry.has(built.track.id)) {
      return fail("DUPLICATE");
    }
    journal.record(registry.snapshot());
    registry.insert(built.track);
    return okay(["OK REGISTER " + built.track.id + " score=" + domain.trackScore(built.track)]);
  }

  function update(args) {
    const field = String(args.field).toLowerCase();
    if (domain.MUTABLE_FIELDS.indexOf(field) === -1) {
      return fail("BAD_ARG");
    }
    const range = FIELD_RANGES[field];
    const value = toInt(args.value, range[0], range[1]);
    if (value.error !== null) {
      return fail(value.error);
    }
    const track = registry.lookup(args.id);
    if (track === null) {
      return fail("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    track[field] = value.value;
    return okay(["OK UPDATE " + track.id + " score=" + domain.trackScore(track)]);
  }

  function remove(args) {
    const track = registry.lookup(args.id);
    if (track === null) {
      return fail("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    registry.remove(track.id);
    return okay(["OK REMOVE " + track.id]);
  }

  function rollback(args) {
    const steps = toInt(args.n, 1, 1000000000);
    if (steps.error !== null) {
      return fail(steps.error);
    }
    if (steps.value > journal.depth()) {
      return fail("NO_HISTORY");
    }
    const state = journal.rewind(steps.value);
    registry.restore(state);
    return okay(["OK ROLLBACK n=" + steps.value + " depth=" + journal.depth()]);
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
