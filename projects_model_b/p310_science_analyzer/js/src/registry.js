"use strict";

function createRegistry() {
  const items = new Map();

  function size() {
    return items.size;
  }

  function contains(sampleId) {
    return items.has(sampleId);
  }

  function get(sampleId) {
    return items.get(sampleId);
  }

  function add(sample) {
    if (items.has(sample.sampleId)) throw new Error("duplicate");
    items.set(sample.sampleId, sample);
  }

  function replace(sample) {
    if (!items.has(sample.sampleId)) throw new Error("missing");
    items.set(sample.sampleId, sample);
  }

  function remove(sampleId) {
    if (!items.has(sampleId)) throw new Error("missing");
    items.delete(sampleId);
  }

  function allSamples() {
    return Array.from(items.values());
  }

  function counters() {
    let totalValue = 0;
    let totalWeight = 0;
    for (const sample of items.values()) {
      totalValue += sample.value;
      totalWeight += sample.weight;
    }
    return { count: items.size, totalValue, totalWeight };
  }

  function groups() {
    return Array.from(new Set(allSamples().map((sample) => sample.group)));
  }

  return { size, contains, get, add, replace, remove, allSamples, counters, groups };
}

module.exports = { createRegistry };
