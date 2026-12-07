"use strict";

const { MAX_NITRO, createRacer, classify, registerRun } = require("./domain");
const { decodeInt, decodeId, exactKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { summary, rankLines } = require("./metrics");
const { rank } = require("./search");

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function accept(lines) {
  return { ok: true, lines };
}

function createEngine(registry, journal, state) {
  function record() {
    journal.record(registry);
  }

  function init(fields) {
    const err = exactKeys(fields, ["track"]);
    if (err !== null) {
      return fail(err);
    }
    const track = decodeInt(fields.track, 200, 2000);
    if (track.error !== null) {
      return fail(track.error);
    }
    registry.clear();
    journal.clear();
    state.track = track.value;
    state.initialized = true;
    record();
    return accept(["OK INIT track=" + track.value]);
  }

  function register(fields) {
    const err = exactKeys(fields, ["id", "accel", "top", "grip"]);
    if (err !== null) {
      return fail(err);
    }
    const ident = decodeId(fields.id);
    if (ident.error !== null) {
      return fail(ident.error);
    }
    const accel = decodeInt(fields.accel, 1, 100);
    if (accel.error !== null) {
      return fail(accel.error);
    }
    const top = decodeInt(fields.top, 100, 400);
    if (top.error !== null) {
      return fail(top.error);
    }
    const grip = decodeInt(fields.grip, 1, 100);
    if (grip.error !== null) {
      return fail(grip.error);
    }
    if (registry.get(ident.value) !== undefined) {
      return fail("DUPLICATE_ID");
    }
    const racer = createRacer(ident.value, accel.value, top.value, grip.value);
    if (!registry.add(racer)) {
      return fail("CAPACITY");
    }
    record();
    const klass = classify(accel.value, top.value, grip.value);
    return accept(["OK REGISTER id=" + ident.value + " class=" + klass]);
  }

  function loadout(fields) {
    const err = exactKeys(fields, ["id", "nitro"]);
    if (err !== null) {
      return fail(err);
    }
    const ident = decodeId(fields.id);
    if (ident.error !== null) {
      return fail(ident.error);
    }
    const nitro = decodeInt(fields.nitro, 0, MAX_NITRO);
    if (nitro.error !== null) {
      return fail(nitro.error);
    }
    const racer = registry.get(ident.value);
    if (racer === undefined) {
      return fail("NOT_FOUND");
    }
    racer.nitro = nitro.value;
    record();
    return accept(["OK LOADOUT id=" + ident.value + " nitro=" + nitro.value]);
  }

  function run(fields) {
    const err = exactKeys(fields, ["id"]);
    if (err !== null) {
      return fail(err);
    }
    const ident = decodeId(fields.id);
    if (ident.error !== null) {
      return fail(ident.error);
    }
    const racer = registry.get(ident.value);
    if (racer === undefined) {
      return fail("NOT_FOUND");
    }
    const previousBest = racer.best;
    const outcome = registerRun(racer, state.track);
    record();
    const lines = [
      "OK RUN id=" + ident.value + " ticks=" + outcome.ticks +
        " score=" + outcome.score + " best=" + racer.best
    ];
    if (previousBest < 0 || outcome.ticks < previousBest) {
      lines.push("ALERT id=" + ident.value + " kind=RECORD_PACE");
    } else if (racer.nitro > 0) {
      lines.push("ALERT id=" + ident.value + " kind=NITRO_BURN");
    }
    return accept(lines);
  }

  function rollback(fields) {
    const err = exactKeys(fields, ["steps"]);
    if (err !== null) {
      return fail(err);
    }
    const steps = decodeInt(fields.steps, 1, 64);
    if (steps.error !== null) {
      return fail(steps.error);
    }
    if (!journal.rollback(registry, steps.value)) {
      return fail("ROLLBACK_EMPTY");
    }
    return accept(["OK ROLLBACK steps=" + steps.value + " racers=" + registry.count()]);
  }

  function leaderboard(fields) {
    const err = exactKeys(fields, [], ["limit", "min_top"]);
    if (err !== null) {
      return fail(err);
    }
    const limitRaw = Object.prototype.hasOwnProperty.call(fields, "limit")
      ? fields.limit : "10";
    const limit = decodeInt(limitRaw, 1, 64);
    if (limit.error !== null) {
      return fail(limit.error);
    }
    let minTop = null;
    if (Object.prototype.hasOwnProperty.call(fields, "min_top")) {
      const parsed = decodeInt(fields.min_top, 100, 400);
      if (parsed.error !== null) {
        return fail(parsed.error);
      }
      minTop = parsed.value;
    }
    const ranked = rank(registry.racers(), limit.value, minTop);
    if (ranked.length === 0) {
      return fail("EMPTY");
    }
    return accept([summary(ranked)].concat(rankLines(ranked)));
  }

  function execute(command, fields) {
    if (command === "INIT") {
      return init(fields);
    }
    if (command === "REGISTER") {
      return register(fields);
    }
    if (command === "LOADOUT") {
      return loadout(fields);
    }
    if (command === "RUN") {
      return run(fields);
    }
    if (command === "ROLLBACK") {
      return rollback(fields);
    }
    if (command === "LEADERBOARD") {
      return leaderboard(fields);
    }
    return fail("UNKNOWN_CMD");
  }

  return { init, register, loadout, run, rollback, leaderboard, execute };
}

function composeEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const state = { initialized: false, track: 0 };
  const engine = createEngine(registry, journal, state);
  return { engine, registry, journal, state };
}

module.exports = { createEngine, composeEngine, fail, accept };
