"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createEngine(registry, journal) {
  // Applies create/set/apply/remove while keeping the journal coherent.
  const stats = { appliedTotal: 0 };

  function create(fields) {
    const presetId = fields.id;
    if (presetId === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    if (!domain.validId(presetId)) {
      return { lines: [], err: "BAD_VALUE" };
    }
    if (registry.has(presetId)) {
      return { lines: [], err: "EXISTS" };
    }
    const name = fields.name !== undefined ? fields.name : "unnamed";
    if (name === "") {
      return { lines: [], err: "BAD_VALUE" };
    }
    for (const key of Object.keys(fields)) {
      if (key !== "id" && key !== "name") {
        return { lines: [], err: "BAD_KEY" };
      }
    }
    const preset = domain.buildPreset(presetId, name);
    journal.capture(registry);
    registry.add(preset);
    return { lines: [`OK CREATE id=${presetId}`], err: null };
  }

  function setParam(fields) {
    const presetId = fields.id;
    const key = fields.key;
    const raw = fields.value;
    if (presetId === undefined || key === undefined || raw === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    const preset = registry.get(presetId);
    if (preset === null) {
      return { lines: [], err: "NOT_FOUND" };
    }
    if (domain.validParam(key)) {
      const decoded = lexer.decodeBounded(raw, -100, 100);
      if (decoded.err !== null) {
        return { lines: [], err: decoded.err };
      }
      journal.capture(registry);
      preset[key] = decoded.value;
      return { lines: [`OK SET id=${presetId} key=${key} value=${decoded.value}`], err: null };
    }
    if (key === "effect") {
      const decoded = lexer.decodeWord(raw, domain.EFFECTS);
      if (decoded.err !== null) {
        return { lines: [], err: decoded.err };
      }
      if (decoded.value === preset.effect) {
        return { lines: [`OK SET id=${presetId} key=effect value=${decoded.value}`], err: null };
      }
      const oldEffect = preset.effect;
      journal.capture(registry);
      preset.effect = decoded.value;
      registry.retag(preset, oldEffect);
      return { lines: [`OK SET id=${presetId} key=effect value=${decoded.value}`], err: null };
    }
    return { lines: [], err: "BAD_KEY" };
  }

  function applyPixel(fields) {
    const presetId = fields.id;
    const rawPx = fields.px;
    if (presetId === undefined || rawPx === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    const preset = registry.get(presetId);
    if (preset === null) {
      return { lines: [], err: "NOT_FOUND" };
    }
    const decoded = lexer.decodeBounded(rawPx, 0, 255);
    if (decoded.err !== null) {
      return { lines: [], err: decoded.err };
    }
    journal.capture(registry);
    preset.applies += 1;
    stats.appliedTotal += 1;
    const out = domain.transformPixel(preset, decoded.value);
    return {
      lines: [`APPLY id=${presetId} out=${out} score=${domain.scoreOf(preset)}`],
      err: null,
    };
  }

  function remove(fields) {
    const presetId = fields.id;
    if (presetId === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    if (!registry.has(presetId)) {
      return { lines: [], err: "NOT_FOUND" };
    }
    journal.capture(registry);
    registry.remove(presetId);
    return { lines: [`OK REMOVE id=${presetId}`], err: null };
  }

  function inspect(fields) {
    const presetId = fields.id;
    if (presetId === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    const preset = registry.get(presetId);
    if (preset === null) {
      return { lines: [], err: "NOT_FOUND" };
    }
    const invariant = domain.checkInvariants(preset);
    if (invariant !== null) {
      return { lines: [], err: invariant };
    }
    const line =
      `INSPECT id=${preset.id} name=${preset.name} brightness=${preset.brightness}` +
      ` contrast=${preset.contrast} saturation=${preset.saturation} effect=${preset.effect}` +
      ` score=${domain.scoreOf(preset)} applies=${preset.applies}`;
    return { lines: [line], err: null };
  }

  function rollback(fields) {
    const raw = fields.steps;
    if (raw === undefined) {
      return { lines: [], err: "MISSING_ARG" };
    }
    const decoded = lexer.decodeBounded(raw, 0, 100000);
    if (decoded.err !== null) {
      return { lines: [], err: decoded.err };
    }
    const undone = journal.rollback(decoded.value, registry);
    return { lines: [`OK ROLLBACK steps=${undone}`], err: null };
  }

  return { create, setParam, applyPixel, remove, inspect, rollback, stats };
}

module.exports = { createEngine };
