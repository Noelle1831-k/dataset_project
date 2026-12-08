"use strict";

const { InputError, asChoice, asInt, asWord } = require("./lexer");
const { SOUNDS, buildPattern, createConfig, renderConfig, validatedStep } = require("./domain");

function createEngine(repo, config, journal) {
  const state = { repo, config };

  function define(fields) {
    const ident = asWord(fields, "id");
    const sound = asChoice(fields, "sound", SOUNDS);
    const steps = asInt(fields, "steps", 8, 64);
    const velocity = asInt(fields, "velocity", 1, 127, false);
    const pattern = buildPattern(ident, sound, steps, velocity === undefined ? 100 : velocity);
    state.repo.add(pattern);
    state.repo.recordChange();
    journal.record(state.repo, state.config, "DEFINE " + ident);
    return [`OK DEFINE id=${ident} sound=${sound} steps=${steps}`];
  }

  function place(fields) {
    const ident = asWord(fields, "id");
    const pattern = state.repo.get(ident);
    const step = validatedStep(pattern, asInt(fields, "step", 0, pattern.steps - 1));
    const supplied = asInt(fields, "velocity", 1, 127, false);
    const velocity = supplied === undefined ? pattern.defaultVelocity : supplied;
    const before = pattern.hits();
    pattern.place(step, velocity);
    const threshold = Math.floor((pattern.steps + 1) / 2);
    state.repo.recordChange();
    state.repo.recordPlacement();
    journal.record(state.repo, state.config, "PLACE " + ident);
    const lines = [`OK PLACE id=${ident} step=${step} velocity=${velocity} hits=${pattern.hits()}`];
    if (before < threshold && threshold <= pattern.hits()) {
      lines.push(`ALERT DENSE id=${ident} hits=${pattern.hits()} threshold=${threshold}`);
    }
    return lines;
  }

  function remove(fields) {
    const ident = asWord(fields, "id");
    const pattern = state.repo.get(ident);
    const step = validatedStep(pattern, asInt(fields, "step", 0, pattern.steps - 1));
    pattern.clear(step);
    state.repo.recordChange();
    journal.record(state.repo, state.config, "REMOVE " + ident);
    return [`OK REMOVE id=${ident} step=${step} hits=${pattern.hits()}`];
  }

  function configure(fields) {
    const next = createConfig(
      asInt(fields, "bpm", 40, 240),
      asInt(fields, "swing", 0, 100),
      asInt(fields, "quantize", 0, 8),
    );
    if (![0, 1, 2, 4, 8].includes(next.quantize)) {
      throw new InputError("BAD_CHOICE", "invalid quantize");
    }
    state.config = next;
    state.repo.recordChange();
    journal.record(state.repo, state.config, "CONFIG");
    return [`OK CONFIG ${renderConfig(next)}`];
  }

  function rollback(fields) {
    const count = asInt(fields, "count", 0, 100000);
    const restored = journal.rollback(count);
    if (restored === null) {
      return [`OK ROLLBACK count=0 history=${journal.depth()}`];
    }
    state.repo = restored.repo;
    state.config = restored.config;
    return [`OK ROLLBACK count=${count} history=${journal.depth()}`];
  }

  return { state, define, place, remove, configure, rollback };
}

module.exports = { createEngine };
