"use strict";

const { parseHex } = require("./parser");

class Store {
  constructor() {
    this.palettes = {};
  }

  get(pid) {
    if (Object.prototype.hasOwnProperty.call(this.palettes, pid)) {
      return this.palettes[pid];
    }
    return undefined;
  }

  exists(pid) {
    return Object.prototype.hasOwnProperty.call(this.palettes, pid);
  }

  create(pid, name, cat) {
    const pal = { id: pid, name: name, cat: cat, colors: [] };
    this.palettes[pid] = pal;
    return pal;
  }

  drop(pid) {
    if (this.exists(pid)) {
      delete this.palettes[pid];
      return true;
    }
    return false;
  }

  ids() {
    return Object.keys(this.palettes).map((key) => Number(key)).sort((a, b) => a - b);
  }

  count() {
    return this.ids().length;
  }

  colorTotal() {
    let total = 0;
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      total += this.palettes[ids[i]].colors.length;
    }
    return total;
  }

  eachColor() {
    const rows = [];
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      const pid = ids[i];
      const colors = this.palettes[pid].colors;
      let index = 0;
      while (index < colors.length) {
        rows.push([pid, index, colors[index]]);
        index += 1;
      }
    }
    return rows;
  }

  clone() {
    const copy = new Store();
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      const pal = this.palettes[ids[i]];
      const colors = [];
      for (let j = 0; j < pal.colors.length; j += 1) {
        colors.push(Object.assign({}, pal.colors[j]));
      }
      copy.palettes[pal.id] = {
        id: pal.id, name: pal.name, cat: pal.cat, colors: colors
      };
    }
    return copy;
  }

  restore(snapshot) {
    this.palettes = snapshot.clone().palettes;
  }
}

function makeColor(hexTok, note) {
  const rgb = parseHex(hexTok);
  if (rgb === null) {
    return null;
  }
  return {
    hex: hexTok.toUpperCase(), r: rgb[0], g: rgb[1], b: rgb[2], note: note
  };
}

module.exports = { Store, makeColor };
