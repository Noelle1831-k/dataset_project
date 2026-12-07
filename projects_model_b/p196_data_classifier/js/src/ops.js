"use strict";

const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let model = null;

  function copyModel() {
    if (model === null) {
      return null;
    }
    const copy = Object.create(null);
    for (const label of Object.keys(model)) {
      copy[label] = { x: model[label].x, y: model[label].y };
    }
    return copy;
  }

  function snapshot() {
    return { samples: registry.snapshot(), model: copyModel() };
  }

  function checkpoint() {
    journal.record(snapshot());
  }

  function register(sample) {
    if (registry.get(sample.ident) !== undefined) {
      return { ok: false, error: "EXISTS" };
    }
    checkpoint();
    registry.add(sample);
    model = null;
    return {
      ok: true,
      kind: "REGISTER",
      id: sample.ident,
      label: sample.label,
      total: registry.count(),
    };
  }

  function update(sample) {
    if (registry.get(sample.ident) === undefined) {
      return { ok: false, error: "NOT_FOUND" };
    }
    checkpoint();
    registry.update(sample);
    model = null;
    return {
      ok: true,
      kind: "UPDATE",
      id: sample.ident,
      label: sample.label,
      total: registry.count(),
    };
  }

  function remove(ident) {
    if (registry.get(ident) === undefined) {
      return { ok: false, error: "NOT_FOUND" };
    }
    checkpoint();
    registry.remove(ident);
    model = null;
    return { ok: true, kind: "REMOVE", id: ident, total: registry.count() };
  }

  function train() {
    const samples = registry.allSamples();
    if (samples.length === 0) {
      return { ok: false, error: "NO_DATA" };
    }
    model = search.rebuildModel(samples);
    return {
      ok: true,
      kind: "TRAIN",
      classes: Object.keys(model).length,
      samples: samples.length,
      accuracy_bps: metrics.accuracyBps(samples, model),
    };
  }

  function predict(x, y) {
    if (model === null) {
      return { ok: false, error: "NO_MODEL" };
    }
    const hit = search.nearestCentroid(model, x, y);
    return {
      ok: true,
      kind: "PREDICT",
      label: hit.label,
      distance: hit.distance,
      centroids: Object.keys(model).length,
    };
  }

  function leaderboard(limit, minCount) {
    if (model === null) {
      return { ok: false, error: "NO_MODEL" };
    }
    return {
      ok: true,
      kind: "LEADERBOARD",
      rows: search.rankClasses(registry.allSamples(), model, limit, minCount),
    };
  }

  function rollback(steps) {
    const restored = journal.restore(steps);
    if (restored.snapshot === null) {
      return { ok: false, error: "NO_HISTORY" };
    }
    registry.restore(restored.snapshot.samples);
    model = restored.snapshot.model;
    return {
      ok: true,
      kind: "ROLLBACK",
      restored: restored.restored,
      total: registry.count(),
      trained: model !== null,
    };
  }

  return { register, update, remove, train, predict, leaderboard, rollback };
}

module.exports = { createEngine };
