"use strict";

const { LIMITS, FILTER_KEYS, ORDERS, clamp, divide } = require("./domain");
const { decodeId, parseInteger } = require("./lexer");
const { evaluateMetrics, renderAsset, renderMetrics } = require("./metrics");
const { collectRows, orderRows, renderRows, topK } = require("./search");

const MAX_FILTER_BOUND = 2000;
const MAX_LIMIT = 1000;

function createEngine(registry, journal) {
  function fail(code) {
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }

  function pass(lines) {
    return { ok: true, lines, stop: false };
  }

  function keysAllowed(args, allowed) {
    const names = Object.keys(args);
    return names.length > 0 && names.every((name) => allowed.includes(name));
  }

  function number(args, key, fallback) {
    const raw = args[key];
    if (raw === undefined) {
      return { value: fallback, error: fallback === undefined ? "SYNTAX" : null };
    }
    const value = parseInteger(raw);
    if (value === null) {
      return { value: null, error: "BAD_ARG" };
    }
    return { value, error: null };
  }

  function target(args) {
    if (args.id === undefined) {
      return { asset: null, error: "SYNTAX" };
    }
    const ident = decodeId(args.id);
    if (ident === null) {
      return { asset: null, error: "BAD_ARG" };
    }
    const asset = registry.find(ident);
    return asset ? { asset, error: null } : { asset: null, error: "NOT_FOUND" };
  }

  function sharpen(samples, strength) {
    const result = [];
    const count = samples.length;
    for (let index = 0; index < count; index += 1) {
      const left = index > 0 ? samples[index - 1] : samples[index];
      const right = index + 1 < count ? samples[index + 1] : samples[index];
      const diff = 2 * samples[index] - left - right;
      result.push(clamp(samples[index] + divide(diff * strength, 100),
        -LIMITS.maxSample, LIMITS.maxSample));
    }
    return result;
  }

  function handleRegister(args) {
    if (!keysAllowed(args, ["id", "w", "h", "base", "intensity"])) {
      return fail("SYNTAX");
    }
    const ident = decodeId(args.id === undefined ? "" : args.id);
    if (ident === null) {
      return fail("BAD_ARG");
    }
    const dims = {};
    for (const key of ["w", "h", "base"]) {
      const decoded = number(args, key);
      if (decoded.error) {
        return fail(decoded.error);
      }
      dims[key] = decoded.value;
    }
    const strength = number(args, "intensity", LIMITS.defaultStrength);
    if (strength.error) {
      return fail(strength.error);
    }
    const okDims = dims.w >= LIMITS.minDim && dims.w <= LIMITS.maxDim
      && dims.h >= LIMITS.minDim && dims.h <= LIMITS.maxDim;
    if (!okDims || dims.base < 0 || dims.base > LIMITS.maxBase) {
      return fail("OUT_OF_RANGE");
    }
    if (strength.value < 0 || strength.value > LIMITS.maxStrength) {
      return fail("OUT_OF_RANGE");
    }
    const asset = registry.create(ident, dims.w, dims.h, dims.base, strength.value);
    return asset ? pass([`OK REGISTER id=${ident}`]) : fail("DUP_ID");
  }

  function handleFeed(args) {
    if (!keysAllowed(args, ["id", "v"])) {
      return fail("SYNTAX");
    }
    const found = target(args);
    if (found.error) {
      return fail(found.error);
    }
    if (args.v === undefined) {
      return fail("SYNTAX");
    }
    const pieces = args.v.split(",");
    if (pieces.length > LIMITS.maxSamples) {
      return fail("OUT_OF_RANGE");
    }
    const values = [];
    for (const piece of pieces) {
      const value = parseInteger(piece);
      if (value === null) {
        return fail("BAD_ARG");
      }
      if (value < -LIMITS.maxSample || value > LIMITS.maxSample) {
        return fail("OUT_OF_RANGE");
      }
      values.push(value);
    }
    found.asset.samples = values;
    return pass([`OK FEED id=${found.asset.ident} n=${values.length}`]);
  }

  function handleEnhance(args) {
    if (!keysAllowed(args, ["id", "strength"])) {
      return fail("SYNTAX");
    }
    const found = target(args);
    if (found.error) {
      return fail(found.error);
    }
    if (found.asset.samples.length === 0) {
      return fail("NO_SAMPLES");
    }
    const strength = number(args, "strength", found.asset.intensity);
    if (strength.error) {
      return fail(strength.error);
    }
    if (strength.value < 0 || strength.value > LIMITS.maxStrength) {
      return fail("OUT_OF_RANGE");
    }
    journal.record(found.asset.ident, found.asset.samples);
    found.asset.samples = sharpen(found.asset.samples, strength.value);
    found.asset.intensity = strength.value;
    const stats = evaluateMetrics(found.asset.samples, found.asset.base, strength.value);
    return pass([`OK ENHANCE id=${found.asset.ident} strength=${strength.value}`
      + ` score=${stats.score} mean=${stats.mean}`]);
  }

  function handleMetrics(args) {
    if (!keysAllowed(args, ["id"])) {
      return fail("SYNTAX");
    }
    const found = target(args);
    if (found.error) {
      return fail(found.error);
    }
    if (found.asset.samples.length === 0) {
      return fail("NO_SAMPLES");
    }
    const stats = evaluateMetrics(found.asset.samples, found.asset.base,
      found.asset.intensity);
    return pass([renderMetrics(found.asset.ident, stats)]);
  }

  function handleFilter(args) {
    if (!keysAllowed(args, ["key", "min", "max", "order", "limit"])) {
      return fail("SYNTAX");
    }
    if (!FILTER_KEYS.includes(args.key)) {
      return fail("BAD_ARG");
    }
    const low = number(args, "min");
    if (low.error) {
      return fail(low.error);
    }
    const high = number(args, "max", MAX_FILTER_BOUND);
    if (high.error) {
      return fail(high.error);
    }
    if (high.value < low.value) {
      return fail("OUT_OF_RANGE");
    }
    const order = args.order === undefined ? "asc" : args.order;
    if (!ORDERS.includes(order)) {
      return fail("BAD_ARG");
    }
    const limit = number(args, "limit", 0);
    if (limit.error) {
      return fail(limit.error);
    }
    if (limit.value < 0 || limit.value > MAX_LIMIT) {
      return fail("OUT_OF_RANGE");
    }
    const rows = collectRows(registry, args.key, low.value, high.value);
    const selected = topK(orderRows(rows, order), limit.value);
    const lines = [`OK FILTER count=${selected.length}`];
    lines.push(...renderRows(registry, selected));
    return pass(lines);
  }

  function handleRollback(args) {
    if (!keysAllowed(args, ["id", "steps"])) {
      return fail("SYNTAX");
    }
    const found = target(args);
    if (found.error) {
      return fail(found.error);
    }
    const steps = number(args, "steps", 1);
    if (steps.error) {
      return fail(steps.error);
    }
    if (steps.value < 1 || steps.value > 16) {
      return fail("OUT_OF_RANGE");
    }
    const snapshot = journal.undo(found.asset.ident, steps.value);
    if (snapshot === null) {
      return fail("NO_HISTORY");
    }
    found.asset.samples = snapshot;
    const stats = evaluateMetrics(snapshot, found.asset.base, found.asset.intensity);
    return pass([`OK ROLLBACK id=${found.asset.ident} steps=${steps.value}`
      + ` score=${stats.score}`]);
  }

  function handleInspect(args) {
    if (!keysAllowed(args, ["id"])) {
      return fail("SYNTAX");
    }
    const found = target(args);
    if (found.error) {
      return fail(found.error);
    }
    const history = journal.depth(found.asset.ident);
    if (found.asset.samples.length === 0) {
      return pass([renderAsset(found.asset, 0, "NONE", history)]);
    }
    const stats = evaluateMetrics(found.asset.samples, found.asset.base,
      found.asset.intensity);
    return pass([renderAsset(found.asset, stats.score, stats.verdict, history)]);
  }

  return { handleRegister, handleFeed, handleEnhance, handleMetrics,
    handleFilter, handleRollback, handleInspect };
}

module.exports = { createEngine };
