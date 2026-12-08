"use strict";

const { DomainError, adjustColor, checkedId, createColor } = require("./domain");
const { createJournal } = require("./journal");
const { parseRange, requireArgs, validateArgs } = require("./lexer");
const { createRegistry } = require("./registry");

const REGISTER_KEYS = ["id", "hue", "sat", "light", "contrast"];
const ADJUST_KEYS = ["id", "hue_delta", "sat_delta", "light_delta", "contrast_delta"];
const REMOVE_KEYS = ["id"];
const ROLLBACK_KEYS = ["steps"];

function renderColor(operation, color) {
  return `OK ${operation} id=${color.ident} hue=${color.hue} sat=${color.sat} ` +
    `light=${color.light} contrast=${color.contrast}`;
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(rawTokens) {
    const args = validateArgs(rawTokens, REGISTER_KEYS);
    requireArgs(args, ["id", "hue", "sat", "light"]);
    const ident = checkedId(args.id);
    const hue = parseRange(args.hue, 0, 359);
    const sat = parseRange(args.sat, 0, 100);
    const light = parseRange(args.light, 0, 100);
    const contrast = parseRange(args.contrast === undefined ? "50" : args.contrast, 0, 100);
    if (registry.has(ident)) {
      throw new DomainError("DUPLICATE");
    }
    const color = createColor(ident, hue, sat, light, contrast);
    journal.record(registry.snapshot());
    registry.add(color);
    return renderColor("REGISTER", color);
  }

  function adjust(rawTokens) {
    const args = validateArgs(rawTokens, ADJUST_KEYS);
    requireArgs(args, ["id"]);
    const hasDelta = ["hue_delta", "sat_delta", "light_delta", "contrast_delta"]
      .some((key) => args[key] !== undefined);
    if (!hasDelta) {
      throw new DomainError("SYNTAX");
    }
    const ident = checkedId(args.id);
    const current = registry.get(ident);
    const hueDelta = parseRange(args.hue_delta === undefined ? "0" : args.hue_delta, -359, 359);
    const satDelta = parseRange(args.sat_delta === undefined ? "0" : args.sat_delta, -100, 100);
    const lightDelta = parseRange(args.light_delta === undefined ? "0" : args.light_delta, -100, 100);
    const contrastDelta = parseRange(
      args.contrast_delta === undefined ? "0" : args.contrast_delta, -100, 100,
    );
    const updated = adjustColor(current, hueDelta, satDelta, lightDelta, contrastDelta);
    journal.record(registry.snapshot());
    registry.update(updated);
    return renderColor("ADJUST", updated);
  }

  function remove(rawTokens) {
    const args = validateArgs(rawTokens, REMOVE_KEYS);
    requireArgs(args, ["id"]);
    const ident = checkedId(args.id);
    registry.get(ident);
    journal.record(registry.snapshot());
    registry.remove(ident);
    return `OK REMOVE id=${ident} remaining=${registry.count()}`;
  }

  function rollback(rawTokens) {
    const args = validateArgs(rawTokens, ROLLBACK_KEYS);
    const steps = parseRange(args.steps === undefined ? "1" : args.steps, 1, 1000);
    const history = journal.rollback(registry, steps);
    return `OK ROLLBACK steps=${steps} history=${history} count=${registry.count()}`;
  }

  return { registry, journal, register, adjust, remove, rollback };
}

module.exports = { REGISTER_KEYS, ADJUST_KEYS, createOperationEngine };
