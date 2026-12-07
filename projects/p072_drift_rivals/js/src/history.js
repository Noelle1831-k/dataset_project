"use strict";

// Undo stack recording snapshots and replaying inverse transitions.

class History {
  constructor(limit) {
    this.items = [];
    this.limit = limit === undefined ? 2000 : limit;
  }

  clear() {
    this.items = [];
  }

  push(snap) {
    this.items.push(snap);
    if (this.items.length > this.limit) {
      this.items.shift();
    }
  }

  depth() {
    return this.items.length;
  }

  rollback(world, k) {
    if (k <= 0 || k > this.items.length) {
      return false;
    }
    let target = null;
    for (let step = 0; step < k; step += 1) {
      target = this.items.pop();
    }
    if (target === null) {
      return false;
    }
    world.restore(target);
    return true;
  }

  peekMeta() {
    if (this.items.length === 0) {
      return null;
    }
    const snap = this.items[this.items.length - 1];
    return [snap.base, snap.segments, Object.keys(snap.saved).length];
  }
}

module.exports = { History };
