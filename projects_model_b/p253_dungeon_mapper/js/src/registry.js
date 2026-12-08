"use strict";

const { COSTS } = require("./domain");

function compareIds(first, second) {
  if (first < second) {
    return -1;
  }
  if (first > second) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const registry = {
    active: false,
    width: 0,
    height: 0,
    budget: 0,
    used: 0,
    tiles: {},
    links: new Set(),

    reset(width, height, budget) {
      this.active = true;
      this.width = width;
      this.height = height;
      this.budget = budget;
      this.used = 0;
      this.tiles = {};
      this.links = new Set();
    },

    get(tileId) {
      return this.tiles[tileId];
    },

    remaining() {
      return this.budget - this.used;
    },

    add(tile) {
      this.tiles[tile.tileId] = tile;
      this.used += COSTS[tile.kind];
    },

    pairKey(first, second) {
      return first <= second ? `${first}\u0000${second}` : `${second}\u0000${first}`;
    },

    link(first, second) {
      this.links.add(this.pairKey(first, second));
    },

    hasLink(first, second) {
      return this.links.has(this.pairKey(first, second));
    },

    degree(tileId) {
      let total = 0;
      for (const key of this.links) {
        const parts = key.split("\u0000");
        if (parts[0] === tileId || parts[1] === tileId) {
          total += 1;
        }
      }
      return total;
    },

    remove(tileId) {
      const tile = this.tiles[tileId];
      delete this.tiles[tileId];
      const kept = new Set();
      let removed = 0;
      for (const key of this.links) {
        const parts = key.split("\u0000");
        if (parts[0] === tileId || parts[1] === tileId) {
          removed += 1;
        } else {
          kept.add(key);
        }
      }
      this.links = kept;
      const cost = COSTS[tile.kind];
      this.used -= cost;
      return { cost, removed };
    },

    snapshot() {
      return {
        width: this.width,
        height: this.height,
        budget: this.budget,
        used: this.used,
        tiles: Object.assign({}, this.tiles),
        links: new Set(this.links),
      };
    },

    restore(state) {
      this.active = true;
      this.width = state.width;
      this.height = state.height;
      this.budget = state.budget;
      this.used = state.used;
      this.tiles = Object.assign({}, state.tiles);
      this.links = new Set(state.links);
    },

    allTiles() {
      return Object.keys(this.tiles)
        .sort(compareIds)
        .map((tileId) => this.tiles[tileId]);
    },
  };
  return registry;
}

module.exports = { createRegistry, compareIds };
