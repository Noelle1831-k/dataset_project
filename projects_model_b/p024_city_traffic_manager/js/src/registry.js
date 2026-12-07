"use strict";

const { MODES, DomainError } = require("./domain");

function createRegistry() {
  let assets = new Map();
  let cap = 100;
  let mode = "balanced";
  let tick = 0;

  function configure(nextCap = 100, nextMode = "balanced") {
    if (!Number.isInteger(nextCap) || nextCap < 1 || nextCap > 1000 ||
        !MODES.includes(nextMode)) {
      throw new DomainError("ARG");
    }
    assets = new Map();
    cap = nextCap;
    mode = nextMode;
    tick = 0;
  }

  function find(ident) {
    return assets.get(ident);
  }

  function insert(asset) {
    assets.set(asset.ident, asset);
  }

  function remove(ident) {
    const asset = assets.get(ident);
    if (asset === undefined) return undefined;
    assets.delete(ident);
    return asset;
  }

  function count() {
    return assets.size;
  }

  function sortedAssets() {
    return Array.from(assets.keys()).sort().map((key) => assets.get(key));
  }

  function totals() {
    let flow = 0;
    let capacity = 0;
    for (const asset of assets.values()) {
      flow += asset.flow;
      capacity += asset.capacity;
    }
    return { flow, capacity };
  }

  function bump() {
    tick += 1;
  }

  return {
    configure, find, insert, remove, count, sortedAssets, totals, bump,
    get cap() { return cap; },
    get mode() { return mode; },
    get tick() { return tick; },
    set tick(value) { tick = value; },
  };
}

module.exports = { createRegistry };
