"use strict";

const { EFFECTS } = require("./domain");

function createRegistry() {
  // Indexed preset repository with per-effect aggregate counters.
  const items = Object.create(null);
  const effectCounts = Object.create(null);
  let seq = 0;
  for (const effect of EFFECTS) {
    effectCounts[effect] = 0;
  }

  function add(preset) {
    const key = preset.id;
    if (key in items) {
      return false;
    }
    seq += 1;
    preset.seq = seq;
    items[key] = preset;
    effectCounts[preset.effect] = (effectCounts[preset.effect] || 0) + 1;
    return true;
  }

  function get(presetId) {
    return items[presetId] !== undefined ? items[presetId] : null;
  }

  function has(presetId) {
    return presetId in items;
  }

  function remove(presetId) {
    const preset = get(presetId);
    if (preset === null) {
      return false;
    }
    delete items[presetId];
    const count = effectCounts[preset.effect] || 0;
    effectCounts[preset.effect] = count > 0 ? count - 1 : 0;
    return true;
  }

  function retag(preset, oldEffect) {
    effectCounts[preset.effect] = (effectCounts[preset.effect] || 0) + 1;
    const count = effectCounts[oldEffect] || 0;
    effectCounts[oldEffect] = count > 0 ? count - 1 : 0;
  }

  function count() {
    return Object.keys(items).length;
  }

  function isEmpty() {
    return count() === 0;
  }

  function sortedIds() {
    return Object.keys(items).sort();
  }

  function sortedPresets() {
    return sortedIds().map((key) => items[key]);
  }

  function snapshot() {
    // Deep copy of the store contents for journal replay.
    const frozen = sortedIds().map((key) => ({ ...items[key] }));
    return { items: frozen, seq };
  }

  function restore(snapshot) {
    for (const key of Object.keys(items)) {
      delete items[key];
    }
    for (const effect of EFFECTS) {
      effectCounts[effect] = 0;
    }
    for (const record of snapshot.items) {
      const copy = { ...record };
      items[copy.id] = copy;
      effectCounts[copy.effect] = (effectCounts[copy.effect] || 0) + 1;
    }
    seq = snapshot.seq;
  }

  return { add, get, has, remove, retag, count, isEmpty, sortedIds, sortedPresets, snapshot, restore };
}

module.exports = { createRegistry };
