"use strict";

const { MAX_LAYERS } = require("./domain");

function createRegistry() {
  const layers = new Map();

  function get(layerId) {
    return layers.get(layerId);
  }

  function has(layerId) {
    return layers.has(layerId);
  }

  function add(layer) {
    if (layers.size >= MAX_LAYERS) return false;
    layers.set(layer.layerId, layer);
    return true;
  }

  function remove(layerId) {
    layers.delete(layerId);
  }

  function restore(layer) {
    layers.set(layer.layerId, layer);
  }

  function count() {
    return layers.size;
  }

  function nextZ() {
    let largest = -1;
    for (const layer of layers.values()) {
      if (layer.z > largest) largest = layer.z;
    }
    return largest + 1;
  }

  function ordered() {
    return Array.from(layers.values()).sort((left, right) => {
      if (left.z !== right.z) return left.z - right.z;
      return left.layerId < right.layerId ? -1 : (left.layerId > right.layerId ? 1 : 0);
    });
  }

  function totals() {
    let strokes = 0;
    let erases = 0;
    let coverage = 0;
    for (const layer of layers.values()) {
      strokes += layer.strokes;
      erases += layer.erases;
      coverage += layer.coverage;
    }
    return { strokes, erases, coverage };
  }

  return { get, has, add, remove, restore, count, nextZ, ordered, totals, layers };
}

module.exports = { createRegistry };
