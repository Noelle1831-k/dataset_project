"use strict";

class Strategy {
  constructor(sid, name, lane, power) {
    this.sid = sid;
    this.name = name;
    this.lane = lane;
    this.power = power;
    this.games = 0;
    this.wins = 0;
    this.turns = 0;
  }

  snapshot() {
    return {
      sid: this.sid,
      name: this.name,
      lane: this.lane,
      power: this.power,
      games: this.games,
      wins: this.wins,
      turns: this.turns,
    };
  }

  restore(snap) {
    this.lane = snap.lane;
    this.power = snap.power;
    this.games = snap.games;
    this.wins = snap.wins;
    this.turns = snap.turns;
  }
}

class Store {
  constructor() {
    this.lanes = 4;
    this.capacity = 128;
    this.items = new Map();
  }

  reset(lanes, capacity) {
    this.lanes = lanes;
    this.capacity = capacity;
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  get(sid) {
    if (!this.items.has(sid)) {
      return undefined;
    }
    return this.items.get(sid);
  }

  has(sid) {
    return this.items.has(sid);
  }

  add(strat) {
    if (this.items.size >= this.capacity) {
      return "ERR CAPACITY";
    }
    if (this.items.has(strat.sid)) {
      return "ERR DUP_ID";
    }
    this.items.set(strat.sid, strat);
    return null;
  }

  insert(strat) {
    this.items.set(strat.sid, strat);
  }

  remove(sid) {
    this.items.delete(sid);
  }

  ordered() {
    const keys = Array.from(this.items.keys()).sort((a, b) => a - b);
    return keys.map((key) => this.items.get(key));
  }

  totalPower() {
    let acc = 0;
    for (const strat of this.items.values()) {
      acc += strat.power;
    }
    return acc;
  }
}

module.exports = { Strategy, Store };
