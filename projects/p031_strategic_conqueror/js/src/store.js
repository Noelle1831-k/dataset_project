const { terrainMul } = require("./parser");

const MAX_TERRITORIES = 256;

function computePower(rec) {
  let mul = terrainMul(rec.terrain);
  if (mul < 0) {
    mul = 100;
  }
  return Math.floor((rec.troops * mul) / 100);
}

function makeRecord(owner, terrain, troops, gold, turn) {
  const rec = { owner, terrain, troops, gold, power: 0, turn };
  rec.power = computePower(rec);
  return rec;
}

function copyRecord(rec) {
  return {
    owner: rec.owner,
    terrain: rec.terrain,
    troops: rec.troops,
    gold: rec.gold,
    power: rec.power,
    turn: rec.turn,
  };
}

class World {
  constructor() {
    this.items = {};
    this.turn = 0;
  }

  reset() {
    this.items = {};
    this.turn = 0;
  }

  get(tid) {
    if (!Object.prototype.hasOwnProperty.call(this.items, tid)) {
      return null;
    }
    return this.items[tid];
  }

  put(tid, rec) {
    this.items[tid] = rec;
  }

  drop(tid) {
    if (Object.prototype.hasOwnProperty.call(this.items, tid)) {
      delete this.items[tid];
    }
  }

  count() {
    return Object.keys(this.items).length;
  }

  snapshot() {
    const snap = {};
    const keys = Object.keys(this.items);
    for (let i = 0; i < keys.length; i += 1) {
      snap[keys[i]] = copyRecord(this.items[keys[i]]);
    }
    return snap;
  }

  restore(snap) {
    const next = {};
    const keys = Object.keys(snap);
    for (let i = 0; i < keys.length; i += 1) {
      next[keys[i]] = copyRecord(snap[keys[i]]);
    }
    this.items = next;
  }

  ids() {
    return Object.keys(this.items).sort();
  }

  owners() {
    const seen = {};
    const out = [];
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      const owner = this.items[ids[i]].owner;
      if (!Object.prototype.hasOwnProperty.call(seen, owner)) {
        seen[owner] = true;
        out.push(owner);
      }
    }
    return out.sort();
  }
}

module.exports = { MAX_TERRITORIES, computePower, makeRecord, copyRecord, World };
