"use strict";

const { scaleFromState } = require("./domain");

const MAX_SCALES = 64;

class RegistryError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createRegistry() {
  const items = new Map();
  const registry = { revision: 0 };

  registry.count = function count() {
    return items.size;
  };

  registry.get = function get(scaleId) {
    return items.get(scaleId);
  };

  registry.allScales = function allScales() {
    const keys = Array.from(items.keys()).sort();
    return keys.map((key) => items.get(key));
  };

  registry.add = function add(scale) {
    if (items.has(scale.scaleId)) {
      throw new RegistryError("EXISTS");
    }
    if (items.size >= MAX_SCALES) {
      throw new RegistryError("FULL");
    }
    items.set(scale.scaleId, scale);
  };

  registry.replace = function replace(scale) {
    if (!items.has(scale.scaleId)) {
      throw new RegistryError("NOT_FOUND");
    }
    items.set(scale.scaleId, scale);
  };

  registry.remove = function remove(scaleId) {
    if (!items.has(scaleId)) {
      throw new RegistryError("NOT_FOUND");
    }
    const scale = items.get(scaleId);
    items.delete(scaleId);
    return scale;
  };

  registry.exportState = function exportState() {
    return {
      revision: registry.revision,
      scales: registry.allScales().map((scale) => scale.toState()),
    };
  };

  registry.loadState = function loadState(state) {
    items.clear();
    for (const row of state.scales) {
      const scale = scaleFromState(row);
      items.set(scale.scaleId, scale);
    }
    registry.revision = state.revision;
  };

  return registry;
}

module.exports = { MAX_SCALES, RegistryError, createRegistry };
