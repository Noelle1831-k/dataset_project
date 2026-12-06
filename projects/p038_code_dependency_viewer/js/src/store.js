"use strict";

class Store {
  constructor() {
    this.mods = new Map();
    this.order = [];
    this.edges = [];
  }

  has(mid) {
    return this.mods.has(mid);
  }

  get(mid) {
    if (!this.mods.has(mid)) {
      return null;
    }
    return this.mods.get(mid);
  }

  count() {
    return this.mods.size;
  }

  addMod(mid, name, kind, lines) {
    this.mods.set(mid, { id: mid, name: name, kind: kind, lines: lines });
    this.order.push(mid);
  }

  delMod(mid) {
    this.mods.delete(mid);
    const idx = this.order.indexOf(mid);
    if (idx >= 0) {
      this.order.splice(idx, 1);
    }
  }

  edgeIndex(a, b) {
    let i = 0;
    while (i < this.edges.length) {
      const e = this.edges[i];
      if (e[0] === a && e[1] === b) {
        return i;
      }
      i += 1;
    }
    return -1;
  }

  addEdge(a, b) {
    this.edges.push([a, b]);
  }

  dropIncident(mid) {
    const keep = [];
    let removed = 0;
    for (let i = 0; i < this.edges.length; i += 1) {
      const e = this.edges[i];
      if (e[0] === mid || e[1] === mid) {
        removed += 1;
      } else {
        keep.push(e);
      }
    }
    this.edges = keep;
    return removed;
  }

  ids() {
    const out = [];
    this.mods.forEach(function (value, key) {
      out.push(key);
    });
    out.sort();
    return out;
  }

  clone() {
    const other = new Store();
    for (let i = 0; i < this.order.length; i += 1) {
      const mid = this.order[i];
      const src = this.mods.get(mid);
      other.mods.set(mid, {
        id: src.id,
        name: src.name,
        kind: src.kind,
        lines: src.lines,
      });
      other.order.push(mid);
    }
    for (let i = 0; i < this.edges.length; i += 1) {
      const e = this.edges[i];
      other.edges.push([e[0], e[1]]);
    }
    return other;
  }
}

module.exports = { Store };
