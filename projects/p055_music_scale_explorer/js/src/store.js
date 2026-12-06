"use strict";

const CAPACITY = 64;

class Scale {
  constructor(sid, name, root, degrees) {
    this.id = sid;
    this.name = name;
    this.root = root;
    this.degrees = degrees.slice();
    this.plays = 0;
    this.rev = 1;
  }

  span() {
    const last = this.degrees[this.degrees.length - 1];
    const first = this.degrees[0];
    return last - first;
  }

  degreeCount() {
    return this.degrees.length;
  }

  noteAt(index) {
    const base = this.root + this.degrees[index % this.degrees.length];
    return base % 12;
  }

  copy() {
    const clone = new Scale(this.id, this.name, this.root, this.degrees);
    clone.plays = this.plays;
    clone.rev = this.rev;
    return clone;
  }
}

class Store {
  constructor() {
    this.slots = [];
  }

  count() {
    return this.slots.length;
  }

  isFull() {
    return this.slots.length >= CAPACITY;
  }

  findIndex(sid) {
    for (let i = 0; i < this.slots.length; i += 1) {
      if (this.slots[i].id === sid) {
        return i;
      }
    }
    return -1;
  }

  get(sid) {
    const idx = this.findIndex(sid);
    if (idx < 0) {
      return null;
    }
    return this.slots[idx];
  }

  insert(scale) {
    if (this.isFull()) {
      return false;
    }
    this.slots.push(scale);
    return true;
  }

  remove(sid) {
    const idx = this.findIndex(sid);
    if (idx < 0) {
      return null;
    }
    const gone = this.slots[idx];
    this.slots.splice(idx, 1);
    return gone;
  }

  restore(scale) {
    if (this.isFull()) {
      return false;
    }
    this.slots.push(scale);
    return true;
  }

  allScales() {
    return this.slots.slice();
  }
}

module.exports = { Scale, Store, CAPACITY };
