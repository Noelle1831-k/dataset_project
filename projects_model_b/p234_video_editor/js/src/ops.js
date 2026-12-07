"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const registryApi = require("./registry");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function createOperations() {
  let registry = registryApi.createRegistry();
  const journal = createJournal();

  function gate() {
    if (!journal.canRecord()) {
      throw new domain.DomainError("FULL");
    }
  }

  function record() {
    journal.record(registry);
  }

  function handleImport(tokens) {
    const values = lexer.parseKv(tokens, ["id", "kind", "dur"],
      ["id", "kind", "dur"]);
    const ident = lexer.requireId(values.id);
    const duration = lexer.intField(values, "dur");
    const asset = domain.createAsset(ident, values.kind, duration);
    gate();
    registryApi.addAsset(registry, asset);
    record();
    return [`OK IMPORT id=${ident} assets=${registryApi.assetCount(registry)}`];
  }

  function handlePlace(tokens) {
    const values = lexer.parseKv(tokens,
      ["asset", "at", "in", "out", "track"],
      ["asset", "at", "in", "out"]);
    const asset = registryApi.getAsset(registry, lexer.requireId(values.asset));
    const track = values.track !== undefined
      ? values.track : domain.defaultTrack(asset.kind);
    if (!domain.trackForKind(asset.kind, track)) {
      throw new domain.DomainError("STATE");
    }
    const start = lexer.intField(values, "at");
    const inMs = lexer.intField(values, "in");
    const outMs = lexer.intField(values, "out");
    gate();
    const clip = registryApi.addClip(registry, asset, track, start,
      inMs, outMs, "none", 0, 0);
    record();
    return [`OK PLACE id=${clip.ident} dur=${clip.duration} clips=${registryApi.clipCount(registry)}`];
  }

  function handleModify(tokens) {
    const values = lexer.parseKv(tokens,
      ["id", "at", "in", "out", "track", "effect", "strength", "gain"],
      ["id"]);
    const fields = ["at", "in", "out", "track", "effect", "strength", "gain"];
    if (!fields.some((key) => Object.prototype.hasOwnProperty.call(values, key))) {
      throw new lexer.LexError("SYNTAX");
    }
    const clip = registryApi.getClip(registry, lexer.requireId(values.id));
    const asset = registryApi.getAsset(registry, clip.asset);
    const start = lexer.intField(values, "at", clip.start);
    const inMs = lexer.intField(values, "in", clip.inMs);
    const outMs = lexer.intField(values, "out", clip.outMs);
    const track = values.track !== undefined ? values.track : clip.track;
    if (!domain.trackForKind(asset.kind, track)) {
      throw new domain.DomainError("STATE");
    }
    let effect = clip.effect;
    let strength = clip.strength;
    if (values.effect !== undefined) {
      effect = values.effect;
      strength = values.strength !== undefined
        ? lexer.intField(values, "strength") : (effect === "none" ? 0 : 50);
    } else if (values.strength !== undefined) {
      strength = lexer.intField(values, "strength");
    }
    const gain = lexer.intField(values, "gain", clip.gain);
    domain.checkEffect(effect, strength);
    domain.checkGain(gain);
    domain.checkTrim(asset, inMs, outMs, start);
    gate();
    const candidate = {
      ...clip, track, start, inMs, outMs, effect, strength, gain,
      duration: outMs - inMs,
    };
    registryApi.replaceClip(registry, candidate);
    record();
    return [`OK MODIFY id=${candidate.ident} start=${start} dur=${candidate.duration} track=${track} effect=${effect} strength=${strength} gain=${gain}`];
  }

  function handleRemove(tokens) {
    const values = lexer.parseKv(tokens, ["id"], ["id"]);
    const ident = lexer.requireId(values.id);
    registryApi.getClip(registry, ident);
    gate();
    registryApi.removeClip(registry, ident);
    record();
    return [`OK REMOVE id=${ident} clips=${registryApi.clipCount(registry)}`];
  }

  function handleRollback(tokens) {
    const values = lexer.parseKv(tokens, ["version"], ["version"]);
    const target = lexer.intField(values, "version");
    registry = journal.restore(target);
    return [`OK ROLLBACK version=${target} assets=${registryApi.assetCount(registry)} clips=${registryApi.clipCount(registry)}`];
  }

  function handleFilter(tokens) {
    return search.runFilter(registry, tokens);
  }

  function handleReport(tokens) {
    return metrics.runReport(registry, tokens);
  }

  return {
    handleImport, handlePlace, handleModify, handleRemove, handleRollback,
    handleFilter, handleReport,
  };
}

module.exports = { createOperations };
