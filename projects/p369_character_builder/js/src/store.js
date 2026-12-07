"use strict";

const { toInt } = require("./parser");

class Character {
  constructor(cid, name, race, klass) {
    this.cid = cid;
    this.name = name;
    this.race = race;
    this.klass = klass;
    this.level = 1;
    this.str = 10;
    this.dex = 10;
    this.int = 10;
    this.vit = 10;
    this.equipped = [];
  }

  snapshot() {
    return [this.cid, this.name, this.race, this.klass, this.level,
      this.str, this.dex, this.int, this.vit, this.equipped.slice()];
  }

  restore(snap) {
    this.cid = snap[0];
    this.name = snap[1];
    this.race = snap[2];
    this.klass = snap[3];
    this.level = snap[4];
    this.str = snap[5];
    this.dex = snap[6];
    this.int = snap[7];
    this.vit = snap[8];
    this.equipped = snap[9].slice();
    return this;
  }

  attrBlock() {
    return [this.str, this.dex, this.int, this.vit];
  }

  equipCount() {
    return this.equipped.length;
  }
}

class Store {
  constructor() {
    this.points = 10;
    this.items = [];
    this.index = new Map();
    this.totalCreated = 0;
    this.totalDeleted = 0;
  }

  reset(points) {
    this.points = points;
    this.items = [];
    this.index = new Map();
    this.totalCreated = 0;
    this.totalDeleted = 0;
    return this;
  }

  lookup(cid) {
    if (cid === undefined || cid === null) {
      return null;
    }
    if (!this.index.has(cid)) {
      return null;
    }
    const pos = this.index.get(cid);
    return this.items[pos];
  }

  has(cid) {
    if (!this.index.has(cid)) {
      return false;
    }
    const pos = this.index.get(cid);
    if (pos < 0 || pos >= this.items.length) {
      return false;
    }
    return this.items[pos].cid === cid;
  }

  pointsIfValid(raw) {
    if (!toInt(raw)) {
      return -1;
    }
    const value = toInt(raw);
    if (value < 1 || value > 100000) {
      return -1;
    }
    return value;
  }

  add(ch) {
    this.index.set(ch.cid, this.items.length);
    this.items.push(ch);
    this.totalCreated += 1;
    return ch;
  }

  remove(cid) {
    if (!this.index.has(cid)) {
      return null;
    }
    const pos = this.index.get(cid);
    const gone = this.items.splice(pos, 1)[0];
    this.index = new Map();
    for (let i = 0; i < this.items.length; i += 1) {
      this.index.set(this.items[i].cid, i);
    }
    this.totalDeleted += 1;
    return gone;
  }

  insertAt(pos, ch) {
    let slot = pos;
    if (slot < 0) {
      slot = 0;
    }
    if (slot > this.items.length) {
      slot = this.items.length;
    }
    this.items.splice(slot, 0, ch);
    this.index = new Map();
    for (let i = 0; i < this.items.length; i += 1) {
      this.index.set(this.items[i].cid, i);
    }
    return ch;
  }

  count() {
    return this.items.length;
  }

  scan() {
    return this.items;
  }
}

module.exports = { Character, Store };
