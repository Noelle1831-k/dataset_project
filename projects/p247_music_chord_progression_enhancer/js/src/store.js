"use strict";

// Progression containers, id ordering and capacity invariants.

const MAX_PROGS = 64;
const MAX_CHORDS = 32;

class Store {
  constructor() {
    this.progs = {};
    this.keys = [];
  }

  count() {
    return this.keys.length;
  }

  exists(pid) {
    return Object.prototype.hasOwnProperty.call(this.progs, pid);
  }

  get(pid) {
    if (!this.exists(pid)) {
      return null;
    }
    return this.progs[pid];
  }

  create(pid, key, mode, chords) {
    this.progs[pid] = {
      id: pid,
      key: key,
      mode: mode,
      chords: chords.slice(),
    };
    this.keys.push(pid);
    this.keys.sort();
  }

  setChords(pid, chords) {
    const prog = this.get(pid);
    if (prog === null) {
      return false;
    }
    prog.chords = chords.slice();
    return true;
  }

  remove(pid) {
    if (!this.exists(pid)) {
      return false;
    }
    delete this.progs[pid];
    const at = this.keys.indexOf(pid);
    if (at >= 0) {
      this.keys.splice(at, 1);
    }
    return true;
  }

  ids() {
    return this.keys.slice();
  }

  totalChords() {
    let total = 0;
    for (let i = 0; i < this.keys.length; i += 1) {
      total += this.progs[this.keys[i]].chords.length;
    }
    return total;
  }

  longest() {
    let best = 0;
    for (let i = 0; i < this.keys.length; i += 1) {
      const n = this.progs[this.keys[i]].chords.length;
      if (n > best) {
        best = n;
      }
    }
    return best;
  }

  snapshot(pid) {
    const prog = this.get(pid);
    if (prog === null) {
      return null;
    }
    return prog.chords.slice();
  }
}

module.exports = { Store: Store, MAX_PROGS: MAX_PROGS, MAX_CHORDS: MAX_CHORDS };
