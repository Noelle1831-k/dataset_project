"use strict";

const { AppError, parseId } = require("./parser");

class Routine {
  constructor(rid, name, duration, priority, energy) {
    this.rid = rid;
    this.name = name;
    this.duration = duration;
    this.priority = priority;
    this.energy = energy;
    this.ok = 0;
    this.skip = 0;
    this.streak = 0;
    this.totalMin = 0;
  }

  clone() {
    const copy = new Routine(this.rid, this.name, this.duration, this.priority, this.energy);
    copy.ok = this.ok;
    copy.skip = this.skip;
    copy.streak = this.streak;
    copy.totalMin = this.totalMin;
    return copy;
  }

  score() {
    return this.priority * 1000 + this.energy * 10 + this.ok * 25 - this.skip * 15;
  }
}

class Store {
  constructor() {
    this.items = {};
    this.order = [];
    this.dirty = true;
  }

  touch() {
    this.dirty = true;
  }

  ids() {
    if (this.dirty) {
      this.order = Object.keys(this.items).sort();
      this.dirty = false;
    }
    return this.order;
  }

  get(rawId) {
    const rid = parseId(rawId);
    const found = this.items[rid];
    if (found === undefined) {
      throw new AppError("ERR MISS");
    }
    return found;
  }

  has(rid) {
    return Object.prototype.hasOwnProperty.call(this.items, rid);
  }

  insert(routine) {
    this.items[routine.rid] = routine;
    this.touch();
  }

  remove(rid) {
    if (this.has(rid)) {
      delete this.items[rid];
      this.touch();
    }
  }

  size() {
    return Object.keys(this.items).length;
  }

  snapshot() {
    const saved = {};
    for (const rid of this.ids()) {
      saved[rid] = this.items[rid].clone();
    }
    return saved;
  }

  restore(saved) {
    const rebuilt = {};
    for (const rid of Object.keys(saved).sort()) {
      rebuilt[rid] = saved[rid].clone();
    }
    this.items = rebuilt;
    this.touch();
  }

  sortedById() {
    const out = [];
    for (const rid of this.ids()) {
      out.push(this.items[rid]);
    }
    return out;
  }
}

module.exports = { Routine, Store };
