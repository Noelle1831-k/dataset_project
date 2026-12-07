"use strict";

const { isLive } = require("./domain");

// Indexed layer repository built as a closure-based factory.
function createRegistry() {
  const layers = new Map();
  let sequence = 0;

  function nextSeq() {
    sequence += 1;
    return sequence;
  }

  function add(layer) {
    if (layers.has(layer.id)) {
      return false;
    }
    layers.set(layer.id, layer);
    return true;
  }

  function find(key) {
    return layers.get(key) === undefined ? null : layers.get(key);
  }

  function drop(key) {
    const layer = find(key);
    if (layer) {
      layers.delete(key);
    }
    return layer;
  }

  function liveLayers() {
    const rows = [];
    layers.forEach((layer) => {
      if (isLive(layer)) {
        rows.push(layer);
      }
    });
    return rows;
  }

  function liveCount() {
    let total = 0;
    layers.forEach((layer) => {
      if (isLive(layer)) {
        total += 1;
      }
    });
    return total;
  }

  function count() {
    return layers.size;
  }

  return { nextSeq, add, find, drop, liveLayers, liveCount, count };
}

module.exports = { createRegistry };
