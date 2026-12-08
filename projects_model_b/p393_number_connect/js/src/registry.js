"use strict";
// Indexed tile repository with ordered path storage and snapshots.
const { createTile, createPath } = require("./domain");

function createRegistry(cap) {
  const reg = {
    cap,
    tiles: new Map(),
    paths: [],
    links: 0,
    reset(nextCap) {
      reg.cap = nextCap;
      reg.tiles = new Map();
      reg.paths = [];
      reg.links = 0;
    },
    isFull() {
      return reg.tiles.size >= reg.cap;
    },
    find(tid) {
      return reg.tiles.get(tid) || null;
    },
    insert(tile) {
      reg.tiles.set(tile.tid, tile);
    },
    pathOf(tile) {
      if (!tile || tile.path === 0) return null;
      return reg.paths[tile.path - 1];
    },
    snapshot() {
      const tiles = Array.from(reg.tiles.values()).map((t) => [t.tid, t.num, t.x, t.y, t.path]);
      const paths = reg.paths.map((p) => [p.head, p.gap, p.score, p.tiles.map((t) => t.tid)]);
      return { cap: reg.cap, tiles, paths, links: reg.links };
    },
    restore(snap) {
      reg.cap = snap.cap;
      reg.links = snap.links;
      reg.tiles = new Map();
      reg.paths = [];
      for (const row of snap.tiles) {
        const tile = createTile(row[0], row[1], row[2], row[3]);
        tile.path = row[4];
        reg.tiles.set(tile.tid, tile);
      }
      for (const row of snap.paths) {
        const chain = createPath(row[0], reg.tiles.get(row[3][0]));
        chain.gap = row[1];
        chain.score = row[2];
        chain.tiles = row[3].map((tid) => reg.tiles.get(tid));
        reg.paths.push(chain);
      }
      return reg;
    },
  };
  return reg;
}

module.exports = { createRegistry };
