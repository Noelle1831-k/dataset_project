"use strict";

const { ParseError } = require("./parser");

const CHARS = {
  RUNNER: [80, 120, 6, 2],
  SNIPER: [70, 90, 12, 1],
  TANK: [140, 70, 5, 5],
  SCOUT: [60, 110, 7, 3],
};
const ZONE_COUNT = 24;
const MAX_SURVIVORS = 64;
const SNAP_LIMIT = 32;

class Survivor {
  constructor(sid, char, zone) {
    const stats = CHARS[char];
    this.sid = sid;
    this.char = char;
    this.zone = zone;
    this.hp = stats[0];
    this.maxHp = stats[0];
    this.stam = stats[1];
    this.maxStam = stats[1];
    this.atk = stats[2];
    this.deff = stats[3];
    this.supply = 0;
    this.score = 0;
    this.alive = true;
  }

  status() {
    return this.alive ? "ALIVE" : "DOWN";
  }

  takeDamage(amount) {
    if (amount <= 0 || !this.alive) {
      return 0;
    }
    this.hp -= amount;
    if (this.hp <= 0) {
      this.hp = 0;
      this.alive = false;
    }
    return amount;
  }

  heal(amount) {
    if (amount <= 0) {
      return;
    }
    this.hp = Math.min(this.maxHp, this.hp + amount);
  }

  spend(amount) {
    if (this.stam < amount) {
      throw new ParseError("STAM");
    }
    this.stam -= amount;
  }

  regen(amount) {
    this.stam = Math.min(this.maxStam, this.stam + amount);
  }
}

class World {
  constructor() {
    this.tick = 0;
    this.survivors = [];
    this.index = new Map();
    this.threat = [];
    for (let z = 0; z < ZONE_COUNT; z += 1) {
      this.threat.push((z * 3) % 7 + 2);
    }
    this.escaped = 0;
    this.snaps = [];
  }

  aliveCount() {
    let total = 0;
    for (const s of this.survivors) {
      if (s.alive) {
        total += 1;
      }
    }
    return total;
  }

  create(sid, char, zone) {
    if (this.index.has(sid)) {
      throw new ParseError("DUP");
    }
    if (this.survivors.length >= MAX_SURVIVORS) {
      throw new ParseError("CAP");
    }
    const survivor = new Survivor(sid, char, zone);
    this.index.set(sid, this.survivors.length);
    this.survivors.push(survivor);
    return survivor;
  }

  find(sid) {
    if (!this.index.has(sid)) {
      throw new ParseError("NOID");
    }
    return this.survivors[this.index.get(sid)];
  }

  remove(sid) {
    if (!this.index.has(sid)) {
      throw new ParseError("NOID");
    }
    const survivor = this.survivors.splice(this.index.get(sid), 1)[0];
    this.index.clear();
    for (let pos = 0; pos < this.survivors.length; pos += 1) {
      this.index.set(this.survivors[pos].sid, pos);
    }
    return survivor;
  }
}

module.exports = { CHARS, ZONE_COUNT, MAX_SURVIVORS, SNAP_LIMIT, Survivor, World };
