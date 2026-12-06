"use strict";

class Snapshot {
  constructor(sid, kind, items, logical, stored, parent, origin) {
    this.sid = sid;
    this.kind = kind;
    this.items = items;
    this.logical = logical;
    this.stored = stored;
    this.parent = parent;
    this.origin = origin;
  }

  savings() {
    return this.logical - this.stored;
  }

  label() {
    if (this.kind === "full") {
      return "F";
    }
    return "I" + this.parent;
  }
}

class Volume {
  constructor(vid, name, size, comp) {
    this.vid = vid;
    this.name = name;
    this.size = size;
    this.comp = comp;
    this.snaps = [];
  }

  ratio() {
    if (this.comp === 1) {
      return 35;
    }
    return 0;
  }

  hasFull() {
    for (let i = 0; i < this.snaps.length; i += 1) {
      if (this.snaps[i].kind === "full") {
        return true;
      }
    }
    return false;
  }

  totals() {
    let logical = 0;
    let stored = 0;
    for (let i = 0; i < this.snaps.length; i += 1) {
      logical += this.snaps[i].logical;
      stored += this.snaps[i].stored;
    }
    return { logical, stored };
  }

  savings() {
    const sums = this.totals();
    return sums.logical - sums.stored;
  }

  truncate(sid) {
    while (this.snaps.length >= sid && this.snaps.length > 0) {
      this.snaps.pop();
    }
  }
}

class Vault {
  constructor() {
    this.volumes = new Map();
    this.nextVid = 1;
  }

  allocVid() {
    const vid = "V" + this.nextVid;
    this.nextVid += 1;
    return vid;
  }

  find(vid) {
    if (this.volumes.has(vid)) {
      return this.volumes.get(vid);
    }
    return null;
  }

  findName(name) {
    for (const vol of this.volumes.values()) {
      if (vol.name === name) {
        return vol;
      }
    }
    return null;
  }

  remove(vid) {
    if (this.volumes.has(vid)) {
      this.volumes.delete(vid);
      return true;
    }
    return false;
  }

  countSnaps() {
    let total = 0;
    for (const vol of this.volumes.values()) {
      total += vol.snaps.length;
    }
    return total;
  }
}

module.exports = { Snapshot, Volume, Vault };
