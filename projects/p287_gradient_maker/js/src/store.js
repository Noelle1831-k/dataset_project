"use strict";

const MAX_GRADIENTS = 64;
const MAX_STOPS = 8;

function rgbOf(hx) {
  return [
    parseInt(hx.slice(0, 2), 16),
    parseInt(hx.slice(2, 4), 16),
    parseInt(hx.slice(4, 6), 16),
  ];
}

function lumOf(r, g, b) {
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

class Gradient {
  constructor(gid, gtype, angle, opacity) {
    this.gid = gid;
    this.gtype = gtype;
    this.angle = angle;
    this.opacity = opacity;
    this.stops = [];
  }

  clone() {
    const other = new Gradient(this.gid, this.gtype, this.angle, this.opacity);
    for (let i = 0; i < this.stops.length; i += 1) {
      const s = this.stops[i];
      other.stops.push([s[0], s[1], s[2], s[3]]);
    }
    return other;
  }

  find(pos) {
    for (let i = 0; i < this.stops.length; i += 1) {
      if (this.stops[i][0] === pos) {
        return i;
      }
    }
    return -1;
  }

  putStop(pos, hx) {
    const rgb = rgbOf(hx);
    const idx = this.find(pos);
    if (idx >= 0) {
      this.stops[idx] = [pos, rgb[0], rgb[1], rgb[2]];
      return false;
    }
    this.stops.push([pos, rgb[0], rgb[1], rgb[2]]);
    return true;
  }

  count() {
    return this.stops.length;
  }

  span() {
    if (this.stops.length < 2) {
      return 0;
    }
    let low = this.stops[0][0];
    let high = low;
    for (let i = 1; i < this.stops.length; i += 1) {
      const pos = this.stops[i][0];
      if (pos < low) {
        low = pos;
      }
      if (pos > high) {
        high = pos;
      }
    }
    return high - low;
  }

  meanLum() {
    if (this.stops.length === 0) {
      return 0;
    }
    let total = 0;
    for (let i = 0; i < this.stops.length; i += 1) {
      const s = this.stops[i];
      total += lumOf(s[1], s[2], s[3]);
    }
    return Math.floor(total / this.stops.length);
  }

  sortedStops() {
    const copy = this.stops.slice();
    copy.sort((a, b) => a[0] - b[0]);
    return copy;
  }
}

class Store {
  constructor() {
    this.data = new Map();
  }

  get(gid) {
    return this.data.get(gid);
  }

  has(gid) {
    return this.data.has(gid);
  }

  create(gid, gtype, angle, opacity) {
    const g = new Gradient(gid, gtype, angle, opacity);
    this.data.set(gid, g);
    return g;
  }

  remove(gid) {
    const g = this.data.get(gid);
    this.data.delete(gid);
    return g;
  }

  size() {
    return this.data.size;
  }

  ids() {
    return Array.from(this.data.keys()).sort();
  }

  snapshot() {
    const ids = this.ids();
    const out = [];
    for (let i = 0; i < ids.length; i += 1) {
      out.push(this.data.get(ids[i]).clone());
    }
    return out;
  }

  restore(snap) {
    this.data = new Map();
    for (let i = 0; i < snap.length; i += 1) {
      const g = snap[i];
      this.data.set(g.gid, g.clone());
    }
  }
}

module.exports = { MAX_GRADIENTS, MAX_STOPS, Gradient, Store, rgbOf, lumOf };
